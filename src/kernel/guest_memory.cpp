#include "hulk/kernel/guest_memory.hpp"
#include <cstring>

namespace hulk::kernel {

GuestMemory::GuestMemory(uint8_t* host_ptr, uint32_t guest_base, uint32_t size)
    : host_(host_ptr), base_(guest_base), size_(size) {}

bool GuestMemory::contains(uint32_t guest, uint32_t len) const {
    if (guest < base_) return false;
    const uint64_t off = static_cast<uint64_t>(guest) - base_;
    return off + len <= size_;
}

uint8_t* GuestMemory::ptr(uint32_t guest, uint32_t len) const {
    return contains(guest, len) ? host_ + (guest - base_) : nullptr;
}

bool GuestMemory::read32(uint32_t g, uint32_t& out) const {
    const uint8_t* p = ptr(g, 4);
    if (!p) return false;
    out = (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | p[3];
    return true;
}
bool GuestMemory::read64(uint32_t g, uint64_t& out) const {
    uint32_t hi, lo;
    if (!read32(g, hi) || !read32(g + 4, lo)) return false;
    out = (uint64_t(hi) << 32) | lo;
    return true;
}
bool GuestMemory::write32(uint32_t g, uint32_t v) const {
    uint8_t* p = ptr(g, 4);
    if (!p) return false;
    p[0] = uint8_t(v >> 24); p[1] = uint8_t(v >> 16); p[2] = uint8_t(v >> 8); p[3] = uint8_t(v);
    return true;
}
bool GuestMemory::write64(uint32_t g, uint64_t v) const {
    return write32(g, uint32_t(v >> 32)) && write32(g + 4, uint32_t(v));
}
bool GuestMemory::zero(uint32_t g, uint32_t len) const {
    uint8_t* p = ptr(g, len);
    if (!p) return false;
    std::memset(p, 0, len);
    return true;
}

RegionAllocator::RegionAllocator(uint32_t lo, uint32_t hi, uint32_t page) : lo_(lo), hi_(hi), page_(page) {}

uint32_t RegionAllocator::allocate(uint32_t size, uint32_t alignment) {
    if (size == 0) return 0;
    std::lock_guard<std::mutex> lock(m_);
    if (alignment < page_) alignment = page_;
    const uint64_t need = (uint64_t(size) + page_ - 1) & ~uint64_t(page_ - 1);
    uint64_t cursor = lo_;
    auto alignUp = [&](uint64_t v) { return (v + alignment - 1) & ~uint64_t(alignment - 1); };
    cursor = alignUp(cursor);
    for (const auto& r : regions_) {
        if (cursor + need <= r.first) break;
        cursor = alignUp(uint64_t(r.first) + r.second);
    }
    if (cursor + need > hi_) return 0;
    regions_[uint32_t(cursor)] = uint32_t(need);
    return uint32_t(cursor);
}

bool RegionAllocator::allocateFixed(uint32_t address, uint32_t size) {
    if (size == 0 || (address & (page_ - 1))) return false;
    std::lock_guard<std::mutex> lock(m_);
    const uint64_t need = (uint64_t(size) + page_ - 1) & ~uint64_t(page_ - 1);
    if (address < lo_ || uint64_t(address) + need > hi_) return false;
    for (const auto& r : regions_) {
        if (uint64_t(address) < uint64_t(r.first) + r.second && r.first < uint64_t(address) + need) return false;
    }
    regions_[address] = uint32_t(need);
    return true;
}

uint32_t RegionAllocator::release(uint32_t address) {
    std::lock_guard<std::mutex> lock(m_);
    auto it = regions_.find(address);
    if (it == regions_.end()) return 0;
    const uint32_t s = it->second;
    regions_.erase(it);
    return s;
}

uint32_t RegionAllocator::regionSize(uint32_t address) const {
    std::lock_guard<std::mutex> lock(m_);
    auto it = regions_.find(address);
    return it == regions_.end() ? 0 : it->second;
}

bool RegionAllocator::insideRegion(uint32_t address, uint32_t size) const {
    std::lock_guard<std::mutex> lock(m_);
    auto it = regions_.upper_bound(address);
    if (it == regions_.begin()) return false;
    --it;
    return uint64_t(address) + size <= uint64_t(it->first) + it->second;
}

uint32_t RegionAllocator::usedBytes() const {
    std::lock_guard<std::mutex> lock(m_);
    uint64_t t = 0;
    for (const auto& r : regions_) t += r.second;
    return uint32_t(t);
}

}  // namespace hulk::kernel
