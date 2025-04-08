#include "ConnectedComponent.h"

ConnectedComponent::ConnectedComponent(int id) 
    : id(id), noPixels(0) {}

void ConnectedComponent::addPixel(int x, int y)
{
    pixels.push_back(std::make_pair(x, y));
    noPixels++;
}

int ConnectedComponent::getId() const
{
    return id;
}

int ConnectedComponent::getSize() const
{
    return noPixels;
}

const std::vector<std::pair<int, int>> &ConnectedComponent::getPixels() const
{
    return pixels;
}
