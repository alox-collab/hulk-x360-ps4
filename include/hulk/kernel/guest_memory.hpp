// Guest (Xbox 360) address space view. Every access is bounds-checked.
// On the PS4 the guest range is mapped at its own address (identity), in host tests it is a plain buffer.
#pragma once
#include <cstdint>
#include <cstddef>
#include <map>
#include "hulk/kernel/sync.hpp"

namespace hulk::kernel {

class GuestMemory {
public:
    // host_ptr points to the byte that represents guest address guest_base.
    GuestMemory(uint8_t* host_ptr, uint32_t guest_base, uint32_t size);

    uint32_t guestBase() const { return base_; }
    uint32_t size() const { return size_; }
    bool contains(uint32_t guest, uint32_t len) const;

    // nullptr if [guest, guest+len) is not inside the guest range.
    uint8_t* ptr(uint32_t guest, uint32_t len = 1) const;

    // Big-endian accessors (Xbox 360 is big-endian). Return false when out of range.
    bool read32(uint32_t guest, uint32_t& out) const;
    bool read64(uint32_t guest, uint64_t& out) const;
    bool write32(uint32_t guest, uint32_t value) const;
    bool write64(uint32_t guest, uint64_t value) const;
    bool zero(uint32_t guest, uint32_t len) const;

private:
    uint8_t* host_;
    uint32_t base_;
    uint32_t size_;
};

// Simple first-fit allocator for page-granular regions inside one guest range.
class RegionAllocator {
public:
    RegionAllocator(uint32_t lo, uint32_t hi, uint32_t page);
    // alignment must be a power of two >= page. Returns 0 on failure.
    uint32_t allocate(uint32_t size, uint32_t alignment);
    // Fixed placement. False if it overlaps an existing region or leaves the range.
    bool allocateFixed(uint32_t address, uint32_t size);
    // Frees the region that STARTS at address; returns its size, or 0 if none.
    uint32_t release(uint32_t address);
    // Size of the region that starts at address (0 if none).
    uint32_t regionSize(uint32_t address) const;
    // True if [address, address+size) lies inside one allocated region.
    bool insideRegion(uint32_t address, uint32_t size) const;
    uint32_t usedBytes() const;

private:
    uint32_t roundUp(uint32_t v) const { return (v + page_ - 1) & ~(page_ - 1); }
    mutable Mutex m_;
    uint32_t lo_, hi_, page_;
    std::map<uint32_t, uint32_t> regions_;  // start -> size
};

}  // namespace hulk::kernel
