#include <string>
#include <vector>
#include <algorithm>
#include <emscripten/bind.h>

struct MemoryBlock {
    int start;
    int size;
    std::string process;
    bool free;
};

class MemoryAllocator {
private:
    int totalSize;
    std::vector<MemoryBlock> blocks;

    void mergeFreeBlocks() {
        for (std::size_t i = 0; i + 1 < blocks.size();) {
            if (blocks[i].free && blocks[i + 1].free) {
                blocks[i].size += blocks[i + 1].size;
                blocks.erase(blocks.begin() + static_cast<long>(i + 1));
            } else {
                ++i;
            }
        }
        int position = 0;
        for (auto &block : blocks) {
            block.start = position;
            position += block.size;
        }
    }

public:
    explicit MemoryAllocator(int size) {
        reset(size);
    }

    void reset(int size) {
        if (size < 1) size = 1;
        totalSize = size;
        blocks.clear();
        blocks.push_back({0, totalSize, "", true});
    }

    int getTotalSize() const {
        return totalSize;
    }

    bool allocate(const std::string &name, int requestedSize, const std::string &algorithm) {
        if (name.empty() || requestedSize <= 0) return false;

        for (const auto &block : blocks) {
            if (!block.free && block.process == name) return false;
        }

        int chosen = -1;

        if (algorithm == "First Fit") {
            for (int i = 0; i < static_cast<int>(blocks.size()); ++i) {
                if (blocks[i].free && blocks[i].size >= requestedSize) {
                    chosen = i;
                    break;
                }
            }
        } else if (algorithm == "Best Fit") {
            int smallest = totalSize + 1;
            for (int i = 0; i < static_cast<int>(blocks.size()); ++i) {
                if (blocks[i].free && blocks[i].size >= requestedSize && blocks[i].size < smallest) {
                    smallest = blocks[i].size;
                    chosen = i;
                }
            }
        } else if (algorithm == "Worst Fit") {
            int largest = -1;
            for (int i = 0; i < static_cast<int>(blocks.size()); ++i) {
                if (blocks[i].free && blocks[i].size >= requestedSize && blocks[i].size > largest) {
                    largest = blocks[i].size;
                    chosen = i;
                }
            }
        }

        if (chosen == -1) return false;

        MemoryBlock oldBlock = blocks[chosen];
        blocks[chosen] = {oldBlock.start, requestedSize, name, false};

        int remaining = oldBlock.size - requestedSize;
        if (remaining > 0) {
            blocks.insert(blocks.begin() + chosen + 1,
                          {oldBlock.start + requestedSize, remaining, "", true});
        }
        return true;
    }

    bool deallocate(const std::string &name) {
        for (auto &block : blocks) {
            if (!block.free && block.process == name) {
                block.free = true;
                block.process = "";
                mergeFreeBlocks();
                return true;
            }
        }
        return false;
    }

    std::vector<MemoryBlock> getBlocks() const {
        return blocks;
    }
};

EMSCRIPTEN_BINDINGS(memory_allocation_module) {
    emscripten::value_object<MemoryBlock>("MemoryBlock")
        .field("start", &MemoryBlock::start)
        .field("size", &MemoryBlock::size)
        .field("process", &MemoryBlock::process)
        .field("free", &MemoryBlock::free);

    emscripten::register_vector<MemoryBlock>("MemoryBlockVector");

    emscripten::class_<MemoryAllocator>("MemoryAllocator")
        .constructor<int>()
        .function("reset", &MemoryAllocator::reset)
        .function("getTotalSize", &MemoryAllocator::getTotalSize)
        .function("allocate", &MemoryAllocator::allocate)
        .function("deallocate", &MemoryAllocator::deallocate)
        .function("getBlocks", &MemoryAllocator::getBlocks);
}
