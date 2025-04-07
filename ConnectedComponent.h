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
        ConnectedComponent();
        ConnectedComponent(int id);
        ConnectedComponent(const ConnectedComponent & other);
        ConnectedComponent(ConnectedComponent && other) noexcept;
        ConnectedComponent & operator=(const ConnectedComponent & other);
        ConnectedComponent & operator=(ConnectedComponent && other) noexcept;
        ~ConnectedComponent();

        void addPixel(int x, int y);
        int getId() const;
        int getSize() const;
        const std::vector< std::pair<int, int>> & getPixels() const;
};

#endif