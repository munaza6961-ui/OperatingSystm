#include "page_replacement.h"
#include <algorithm>
#include <stdexcept>

namespace novaos {
PageReplacementResult PageReplacement::run(const std::vector<int>& refs,
    int frameCount, PageAlgorithm algorithm) {
    if (frameCount <= 0) throw std::invalid_argument("Frame count must be positive.");
    PageReplacementResult result;
    std::vector<int> frames(static_cast<std::size_t>(frameCount), -1);
    std::vector<int> fifoOrder;
    int fifoNext = 0;

    for (std::size_t i = 0; i < refs.size(); ++i) {
        int page = refs[i];
        auto found = std::find(frames.begin(), frames.end(), page);
        PageStep step;
        step.page = page;

        if (found != frames.end()) {
            step.hit = true;
            ++result.pageHits;
        } else {
            ++result.pageFaults;
            auto empty = std::find(frames.begin(), frames.end(), -1);
            int slot = -1;

            if (empty != frames.end()) {
                slot = static_cast<int>(empty - frames.begin());
            } else if (algorithm == PageAlgorithm::FIFO) {
                slot = fifoNext;
            } else if (algorithm == PageAlgorithm::LRU) {
                int oldestUse = -1;
                for (int f = 0; f < frameCount; ++f) {
                    int last = -1;
                    for (int k = static_cast<int>(i) - 1; k >= 0; --k)
                        if (refs[static_cast<std::size_t>(k)] == frames[static_cast<std::size_t>(f)]) {
                            last = k; break;
                        }
                    if (last < oldestUse || oldestUse == -1) {
                        oldestUse = last;
                        slot = f;
                    }
                }
            } else { // Optimal: replace the page whose next use is farthest away.
                int farthest = -1;
                for (int f = 0; f < frameCount; ++f) {
                    int nextUse = -1;
                    for (std::size_t k = i + 1; k < refs.size(); ++k)
                        if (refs[k] == frames[static_cast<std::size_t>(f)]) {
                            nextUse = static_cast<int>(k); break;
                        }
                    if (nextUse == -1) { slot = f; break; }
                    if (nextUse > farthest) { farthest = nextUse; slot = f; }
                }
            }

            step.replacedPage = frames[static_cast<std::size_t>(slot)];
            frames[static_cast<std::size_t>(slot)] = page;
            if (algorithm == PageAlgorithm::FIFO) fifoNext = (fifoNext + 1) % frameCount;
        }

        step.frames = frames;
        result.steps.push_back(step);
    }
    return result;
}
}
