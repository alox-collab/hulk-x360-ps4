// Import registry for the Xbox 360 kernel (xboxkrnl) and XAM libraries.
// Every known ordinal has an entry. Entries start as Unimplemented (safe stub that logs once and
// returns STATUS_NOT_IMPLEMENTED). A handler is bound only when real behaviour exists.
#pragma once
#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>
#include <atomic>
#include <mutex>
#include <memory>
#include <unordered_map>

namespace hulk::kernel {

enum class Library : uint8_t { Kernel, Xam };
enum class ImportKind : uint8_t { Function, Variable };

// Unimplemented: no handler, call returns STATUS_NOT_IMPLEMENTED and is logged.
// Stub:          handler exists but only logs/returns a fixed value. NOT a working implementation.
// Partial:       real behaviour for the common case; known gaps listed in the notes.
// Implemented:   believed complete for this project's needs (none are claimed yet).
enum class Status : uint8_t { Unimplemented, Stub, Partial, Implemented };

constexpr uint32_t kStatusSuccess = 0x00000000;
constexpr uint32_t kStatusTimeout = 0x00000102;
constexpr uint32_t kStatusInvalidHandle = 0xC0000008;
constexpr uint32_t kStatusInvalidParameter = 0xC000000D;
constexpr uint32_t kStatusNotImplemented = 0xC0000002;
constexpr uint32_t kStatusNoMemory = 0xC0000017;
constexpr uint32_t kStatusConflictingAddresses = 0xC0000018;
constexpr uint32_t kStatusAccessViolation = 0xC0000005;

struct ImportInfo {
    Library lib;
    uint32_t ordinal;
    const char* name;
    ImportKind kind;
};

// PowerPC calling convention: integer arguments r3..r10, result in r3.
struct CallArgs {
    uint64_t r[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    uint32_t u32(size_t i) const { return static_cast<uint32_t>(r[i]); }
};

class KernelState;
using Handler = uint64_t (*)(KernelState&, const CallArgs&);

struct ImportEntry {
    ImportInfo info;
    Status status = Status::Unimplemented;
    Handler handler = nullptr;
    const char* signature = nullptr;  // C-like signature where known
    const char* notes = nullptr;      // known gaps
    std::atomic<uint64_t> calls{0};
    std::atomic<bool> logged{false};
};

class Registry {
public:
    Registry();
    size_t size() const { return entries_.size(); }
    ImportEntry* find(Library lib, uint32_t ordinal);
    ImportEntry* findByName(Library lib, const char* name);
    // Binds a handler; returns false if the name is not in the table.
    bool bind(Library lib, const char* name, Status status, const char* signature, const char* notes, Handler h);
    // Executes a call. Unbound entries return kStatusNotImplemented and are logged once.
    uint64_t dispatch(KernelState& ks, Library lib, uint32_t ordinal, const CallArgs& args);

    size_t count(Library lib, Status s) const;
    size_t countLibrary(Library lib) const;
    // Plain-text report of all non-Unimplemented entries and call counts.
    std::string report() const;
    // CSV of every import: library,ordinal,name,kind,status,signature
    std::string csv() const;

private:
    std::vector<std::unique_ptr<ImportEntry>> entries_;
    std::vector<ImportEntry*> byOrdinal_[2];  // direct index by ordinal (O(1) find), one per library
    std::unordered_map<std::string, ImportEntry*> byName_[2];
};

}  // namespace hulk::kernel
