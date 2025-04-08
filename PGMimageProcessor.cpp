#include <queue>
#include <limits>
#include <algorithm>
#include <string>
#include <string.h>
#include "PGMimageProcessor.h"

using namespace std;

PGMimageProcessor::PGMimageProcessor(const std::string &filename) {
    // Use PGMimage to read the file
    pgmImage.read(filename);
    
    // Get dimensions from PGMimage
    pgmImage.getDims(width, height);
}

void PGMimageProcessor::findConnectedComponent(unsigned char *image, int x, int y, ConnectedComponent &component) {
    queue<pair<int, int>> pixelQueue;
    pixelQueue.push(make_pair(x, y));
    
    // Mark the starting pixel as processed by setting it to 0
    image[y * width + x] = 0;
    component.addPixel(x, y);
    
    // Process the queue
    while (!pixelQueue.empty()) {
        pair<int, int> currentPixel = pixelQueue.front();
        pixelQueue.pop();
        
        int cx = currentPixel.first;
        int cy = currentPixel.second;
        
        // Check 4-connected neighbors (N, E, S, W)
        const int dx[4] = {0, 1, 0, -1};  // E, S, W, N
        const int dy[4] = {-1, 0, 1, 0};  // E, S, W, N
        
        for (int i = 0; i < 4; i++) {
            int nx = cx + dx[i];
            int ny = cy + dy[i];
            
            // Check if the neighbor is within image bounds and is a foreground pixel
            if (nx >= 0 && nx < width && ny >= 0 && ny < height && image[ny * width + nx] == 255) {
                // Mark as processed and add to component
                image[ny * width + nx] = 0;
                component.addPixel(nx, ny);
                
                // Add to queue for further processing
                pixelQueue.push(make_pair(nx, ny));
            }
        }
    }
}

int PGMimageProcessor::extractComponents(unsigned char threshold, int minValidSize) {
    components.clear();
    
    // Get image buffer from PGMimage
    const unsigned char* originalBuffer = pgmImage.getBuffer();
    if (!originalBuffer) {
        cerr << "No image data to process" << endl;
        return 0;
    }
    
    // Create a binary image based on the threshold (using 1D array)
    unsigned char* binaryImage = new unsigned char[width * height];
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            binaryImage[i * width + j] = (originalBuffer[i * width + j] >= threshold) ? 255 : 0;
        }
    }
    
    // Extract connected components
    int componentId = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (binaryImage[y * width + x] == 255) {  // Found a foreground pixel
                auto component = make_unique<ConnectedComponent>(componentId++);
                findConnectedComponent(binaryImage, x, y, *component);
                
                // Only keep components that meet the minimum size requirement
                if (component->getSize() >= minValidSize) {
                    components.push_back(std::move(component));
                }
            }
        }
    }
    
    // Clean up the binary image
    delete[] binaryImage;
    
    return components.size();
}

int PGMimageProcessor::filterComponentsBySize(int minSize, int maxSize) {
    auto newEnd = std::remove_if(components.begin(), components.end(),
        [minSize, maxSize](const auto& component) {
            int size = component->getSize();
            return size < minSize || size > maxSize;
        });
    
    components.erase(newEnd, components.end());
    return components.size();
}

bool PGMimageProcessor::writeComponents(const std::string &outFileName) {
    if (components.empty()) {
        cerr << "No components to write - component list is empty" << endl;
        return false;
    }
    
    if (width == 0 || height == 0) {
        cerr << "Invalid image dimensions: width=" << width << ", height=" << height << endl;
        return false;
    }
    
    // Create a blank (all zeros) output image using 1D array
    unsigned char* outputBuffer = new unsigned char[width * height];
    memset(outputBuffer, 0, width * height);  // Initialize to all zeros
    
    // Set all pixels from all components to 255
    for (const auto& component : components) {
        for (const auto& pixel : component->getPixels()) {
            int x = pixel.first;
            int y = pixel.second;
            if (x >= 0 && x < width && y >= 0 && y < height) {
                outputBuffer[y * width + x] = 255;
            }
        }
    }
    
    // Create a PGMimage and set its data
    PGMimage outputImage;
    outputImage.setImageData(outputBuffer, width, height);
    
    // Write the image using PGMimage's write method
    outputImage.write(outFileName);
    
    // Clean up
    delete[] outputBuffer;
    
    return true;
}

int PGMimageProcessor::getComponentCount(void) const {
    return components.size();
}

int PGMimageProcessor::getLargestSize(void) const {
    if (components.empty()) {
        return 0;
    }

    auto maxElement = std::max_element(components.begin(), components.end(),
        [](const auto& a, const auto& b) {
            return a->getSize() < b->getSize();
        });
    
    return (*maxElement)->getSize();
}

int PGMimageProcessor::getSmallestSize(void) const {
    if (components.empty()) {
        return 0;
    }

    auto minElement = std::min_element(components.begin(), components.end(),
        [](const auto& a, const auto& b) {
            return a->getSize() < b->getSize();
        });
    
    return (*minElement)->getSize();
}

void PGMimageProcessor::printComponentData(const ConnectedComponent &theComponent) const {
    cout << "Component ID: " << theComponent.getId() <<
        ", Number of Pixels: " << theComponent.getSize() << endl;
}