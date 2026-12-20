#include "hulk/kernel/registry.hpp"
#include "hulk/kernel/kernel.hpp"
#include <cstdio>
#include <cstring>

namespace hulk::kernel {

namespace {
const ImportInfo kTable[] = {
#include "registry_data.inc"
};
const char* libName(Library l) { return l == Library::Kernel ? "xboxkrnl" : "xam"; }
const char* statusName(Status s) {
    switch (s) {
        case Status::Unimplemented: return "unimplemented";
        case Status::Stub: return "stub";
        case Status::Partial: return "partial";
        case Status::Implemented: return "implemented";
    }
    return "?";
}
}  // namespace

Registry::Registry() {
    entries_.reserve(sizeof(kTable) / sizeof(kTable[0]));
    for (const ImportInfo& i : kTable) {
        auto e = std::make_unique<ImportEntry>();
        e->info = i;
        entries_.push_back(std::move(e));
    }
    for (auto& e : entries_) {
        const int l = static_cast<int>(e->info.lib);
        if (byOrdinal_[l].size() <= e->info.ordinal) byOrdinal_[l].resize(e->info.ordinal + 1, nullptr);
        if (!byOrdinal_[l][e->info.ordinal]) byOrdinal_[l][e->info.ordinal] = e.get();  // first wins
        byName_[l].emplace(e->info.name, e.get());
    }
}

ImportEntry* Registry::find(Library lib, uint32_t ordinal) {
    const auto& v = byOrdinal_[static_cast<int>(lib)];
    return ordinal < v.size() ? v[ordinal] : nullptr;
}

ImportEntry* Registry::findByName(Library lib, const char* name) {
    const auto& m = byName_[static_cast<int>(lib)];
    auto it = m.find(name);
    return it == m.end() ? nullptr : it->second;
}

bool Registry::bind(Library lib, const char* name, Status status, const char* signature, const char* notes, Handler h) {
    ImportEntry* e = findByName(lib, name);
    if (!e || e->info.kind != ImportKind::Function) return false;
    e->status = status;
    e->handler = h;
    e->signature = signature;
    e->notes = notes;
    return true;
}

uint64_t Registry::dispatch(KernelState& ks, Library lib, uint32_t ordinal, const CallArgs& args) {
    ImportEntry* e = find(lib, ordinal);
    if (!e) {
        ks.log("UNKNOWN import %s ordinal 0x%X (not in table)", libName(lib), ordinal);
        return kStatusNotImplemented;
    }
    e->calls.fetch_add(1, std::memory_order_relaxed);
    if (!e->handler) {
        if (!e->logged.exchange(true))
            ks.log("UNIMPLEMENTED import %s!%s (0x%X) called; returning STATUS_NOT_IMPLEMENTED", libName(lib), e->info.name, ordinal);
        return kStatusNotImplemented;
    }
    return e->handler(ks, args);
}

size_t Registry::count(Library lib, Status s) const {
    size_t n = 0;
    for (const auto& e : entries_)
        if (e->info.lib == lib && e->status == s && e->info.kind == ImportKind::Function) ++n;
    return n;
}

size_t Registry::countLibrary(Library lib) const {
    size_t n = 0;
    for (const auto& e : entries_)
        if (e->info.lib == lib && e->info.kind == ImportKind::Function) ++n;
    return n;
}

std::string Registry::report() const {
    std::string out;
    char line[320];
    for (const auto& e : entries_) {
        if (e->status == Status::Unimplemented && e->calls.load() == 0) continue;
        std::snprintf(line, sizeof line, "%-9s 0x%04X %-44s %-13s calls=%llu\n", libName(e->info.lib), e->info.ordinal,
                      e->info.name, statusName(e->status), (unsigned long long)e->calls.load());
        out += line;
    }
    return out;
}

std::string Registry::csv() const {
    std::string out = "library,ordinal,name,kind,status,signature\n";
    char line[400];
    for (const auto& e : entries_) {
        std::snprintf(line, sizeof line, "%s,0x%04X,%s,%s,%s,\"%s\"\n", libName(e->info.lib), e->info.ordinal, e->info.name,
                      e->info.kind == ImportKind::Function ? "function" : "variable", statusName(e->status),
                      e->signature ? e->signature : "");
        out += line;
    }
    return out;
}

}  // namespace hulk::kernel
