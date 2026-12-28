#pragma once

#include <cmath>

namespace ScrollbarFix {
struct EdgeMargins {
    int top = 0;
    int right = 0;
    int bottom = 0;
    int left = 0;
};

struct Rule {
    int scrollbarWidth = 0;
    int gapTop = 0;
    int gapBottom = 0;
    int gapsFullscreen = 0;
    EdgeMargins edgeMargins;
};

// Coordinates are window-local logical pixels. Right and bottom are exclusive,
// as they are for the window's own rectangle. Oversized gaps leave no strip.
inline bool contains(const Rule& rule, double x, double y, double width, double height, bool fullscreen = false) {
    const int top = fullscreen ? rule.gapsFullscreen : rule.gapTop;
    const int bottom = fullscreen ? rule.gapsFullscreen : rule.gapBottom;
    return rule.scrollbarWidth > 0 && top >= 0 && bottom >= 0 &&
           std::isfinite(x) && std::isfinite(y) && std::isfinite(width) && std::isfinite(height) &&
           width > 0 && height > 0 && x >= 0 && x < width && y >= 0 && y < height &&
           x >= width - rule.scrollbarWidth && y >= top && y < height - bottom;
}

// Move a position lying within a margin to that margin's inner end: with a start
// margin of 3, positions 0 to 3 become 3; with an end margin of 1, the last pixel
// of 1920 becomes 1919. Positions outside the window belong to drags and stay
// untouched, as does everything when the margins leave no room between them.
inline double applyMargins(double position, double size, int start, int end) {
    if (start + static_cast<double>(end) >= size)
        return position;
    if (position >= 0 && position < start)
        return start;
    if (position <= size && position > size - end)
        return size - end;
    return position;
}
}
