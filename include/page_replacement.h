#ifndef NOVAOS_PAGE_REPLACEMENT_H
#define NOVAOS_PAGE_REPLACEMENT_H
#include <vector>
#include <string>

namespace novaos {
enum class PageAlgorithm { FIFO, LRU, Optimal };
struct PageStep {
    int page = 0;
    std::vector<int> frames; // -1 indicates an empty frame.
    bool hit = false;
    int replacedPage = -1;
};
struct PageReplacementResult {
    std::vector<PageStep> steps;
    int pageHits = 0;
    int pageFaults = 0;
};
class PageReplacement {
public:
    static PageReplacementResult run(const std::vector<int>& referenceString,
        int frameCount, PageAlgorithm algorithm);
};
}
#endif
