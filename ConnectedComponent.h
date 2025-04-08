#ifndef CONNECTED_COMPONENT_H
#define CONNECTED_COMPONENT_H

#include <vector>
#include <utility>

class ConnectedComponent {
    private:
        int id;
        std::vector< std::pair<int, int> > pixels;
    public:
        ConnectedComponent(int id);
        ~ConnectedComponent() = default;

        ConnectedComponent(const ConnectedComponent &other) = default;
        ConnectedComponent& operator=(const ConnectedComponent &other) = default;

        ConnectedComponent(ConnectedComponent &&other) noexcept = default;
        ConnectedComponent& operator=(ConnectedComponent &&other) noexcept = default;

        void addPixel(int x, int y) {
            pixels.push_back(std::make_pair(x, y));
        }
        int getId() const { return id; };
        int getSize() const { return pixels.size(); };
        const std::vector< std::pair<int, int>> & getPixels() const { return pixels; };
};

#endif