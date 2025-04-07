#ifndef CONNECTED_COMPONENT_H
#define CONNECTED_COMPONENT_H

#include <vector>
#include <utility>

class ConnectedComponent {
    private:
        int id;
        int noPixels;
        std::vector< std::pair<int, int> > coOrds;
    public:
        ConnectedComponent(int id);
        ~ConnectedComponent() = default;

        ConnectedComponent(const ConnectedComponent &other) = default;
        ConnectedComponent& operator=(const ConnectedComponent &other) = default;

        ConnectedComponent(ConnectedComponent &&other) noexcept = default;
        ConnectedComponent& operator=(ConnectedComponent &&other) noexcept = default;

        void addPixel(int x, int y);
        int getId() const;
        int getSize() const;
        const std::vector< std::pair<int, int>> & getPixels() const;
};

#endif