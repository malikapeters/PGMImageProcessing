#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <queue>
#include <limits>
#include <algorithm>

#include "PGMimageProcessor.h"
#include <string.h>

using namespace std;

PGMimageProcessor::PGMimageProcessor(const std::string &filename)
    : imageData(nullptr), width(0), height(0), maxVal(0) {
        readPGM(filename);
}

PGMimageProcessor::~PGMimageProcessor()
{
    if (imageData) {
        for (int i=0; i<height; i++) {
            delete[] imageData[i];
        }
        delete[] imageData;
        imageData = nullptr;
    }
}

PGMimageProcessor::PGMimageProcessor(const PGMimageProcessor &other)
    : width(other.width), height(other.height), maxVal(other.maxVal) {
        if (other.imageData) {
            imageData = new unsigned char*[height];
            for (int i=0; i<height; i++) {
                imageData[i] = new unsigned char[width];
                memcpy(imageData[i], other.imageData[i], width);
            }
        } else {
            imageData = nullptr;
        }

        for (const auto& component : other.components) {
            components.push_back(make_unique<ConnectedComponent>(*component));
        }
}

PGMimageProcessor::PGMimageProcessor(PGMimageProcessor &&other) noexcept
    : imageData(other.imageData), width(other.width), height(other.height), 
      maxVal(other.maxVal), components(std::move(other.components)) {
        other.imageData = nullptr;
        other.width = 0;
        other.height = 0;
        other.maxVal = 0;
}

PGMimageProcessor& PGMimageProcessor::operator=(const PGMimageProcessor &other)
{
    if (this != &other) {
        // Clean up existing resources
        if (imageData) {
            for (int i = 0; i < height; i++) {
                delete[] imageData[i];
            }
            delete[] imageData;
        }
        
        // Copy from other
        width = other.width;
        height = other.height;
        maxVal = other.maxVal;
        
        // Deep copy of image data
        if (other.imageData) {
            imageData = new unsigned char*[height];
            for (int i = 0; i < height; i++) {
                imageData[i] = new unsigned char[width];
                memcpy(imageData[i], other.imageData[i], width);
            }
        } else {
            imageData = nullptr;
        }
        
        // Deep copy of components
        components.clear();
        for (const auto& component : other.components) {
            components.push_back(make_unique<ConnectedComponent>(*component));
        }
    }
    return *this;
}

PGMimageProcessor& PGMimageProcessor::operator=(PGMimageProcessor &&other) noexcept
{
    if (this != &other) {
        // Clean up existing resources
        if (imageData) {
            for (int i = 0; i < height; i++) {
                delete[] imageData[i];
            }
            delete[] imageData;
        }
        
        // Move from other
        imageData = other.imageData;
        width = other.width;
        height = other.height;
        maxVal = other.maxVal;
        components = std::move(other.components);
        
        // Set other's pointers to null
        other.imageData = nullptr;
        other.width = 0;
        other.height = 0;
        other.maxVal = 0;
    }
    return *this;
}

void PGMimageProcessor::findConnectedComponent(unsigned char **image, int x, int y, ConnectedComponent &component)
{
    queue<pair<int, int>> pixelQueue;
    pixelQueue.push(make_pair(x, y));
    
    // Mark the starting pixel as processed by setting it to 0
    image[y][x] = 0;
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
            if (nx >= 0 && nx < width && ny >= 0 && ny < height && image[ny][nx] == 255) {
                // Mark as processed and add to component
                image[ny][nx] = 0;
                component.addPixel(nx, ny);
                
                // Add to queue for further processing
                pixelQueue.push(make_pair(nx, ny));
            }
        }
    }
}

int PGMimageProcessor::extractComponents(unsigned char threshold, int minValidSize)
{
    components.clear();
    
    if (!imageData) {
        cerr << "No image data to process" << endl;
        return 0;
    }
    
    // Create a binary image based on the threshold
    unsigned char** binaryImage = new unsigned char*[height];
    for (int i = 0; i < height; i++) {
        binaryImage[i] = new unsigned char[width];
        for (int j = 0; j < width; j++) {
            binaryImage[i][j] = (imageData[i][j] >= threshold) ? 255 : 0;
        }
    }
    
    // Extract connected components
    int componentId = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (binaryImage[y][x] == 255) {  // Found a foreground pixel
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
    for (int i = 0; i < height; i++) {
        delete[] binaryImage[i];
    }
    delete[] binaryImage;
    
    return components.size();
}

int PGMimageProcessor::filterComponentsBySize(int minSize, int maxSize)
{
    auto newEnd = std::remove_if(components.begin(), components.end(),
        [minSize, maxSize](const auto& component) {
            int size = component->getSize();
            return size < minSize || size > maxSize;
        });
    
    components.erase(newEnd, components.end());
    return components.size();
}

bool PGMimageProcessor::writeComponents(const std::string &outFileName)
{
    if (components.empty()) {
        cerr << "No components to write - component list is empty" << endl;
        return false;
    }
    
    if (width == 0 || height == 0) {
        cerr << "Invalid image dimensions: width=" << width << ", height=" << height << endl;
        return false;
    }
    
    // Create a blank (all zeros) output image
    unsigned char** outputImage = new unsigned char*[height];
    for (int i = 0; i < height; i++) {
        outputImage[i] = new unsigned char[width];
        memset(outputImage[i], 0, width);  // Initialize to all zeros
    }
    
    // Set all pixels from all components to 255
    for (const auto& component : components) {
        for (const auto& pixel : component->getPixels()) {
            int x = pixel.first;
            int y = pixel.second;
            if (x >= 0 && x < width && y >= 0 && y < height) {
                outputImage[y][x] = 255;
            }
        }
    }
    
    // Write to PGM file
    ofstream ofs(outFileName, ios::binary);
    if (!ofs) {
        cerr << "Failed to open file for writing: " << outFileName << endl;
        // Clean up
        for (int i = 0; i < height; i++) {
            delete[] outputImage[i];
        }
        delete[] outputImage;
        return false;
    }
    
    // Write header
    ofs << "P5\n";
    ofs << "# Generated by PGMimageProcessor\n";
    ofs << width << " " << height << "\n";
    ofs << 255 << "\n";
    
    // Write binary data row by row
    for (int i = 0; i < height; i++) {
        ofs.write(reinterpret_cast<char*>(outputImage[i]), width);
        
        if (ofs.fail()) {
            cerr << "Error writing image data to file: " << outFileName << endl;
            
            // Clean up
            for (int i = 0; i < height; i++) {
                delete[] outputImage[i];
            }
            delete[] outputImage;
            
            return false;
        }
    }
    
    // Clean up
    for (int i = 0; i < height; i++) {
        delete[] outputImage[i];
    }
    delete[] outputImage;
    
    return true;
}

int PGMimageProcessor::getComponentCount(void) const
{
    return components.size();
}

int PGMimageProcessor::getLargestSize(void) const
{
    if (components.empty()) {
        return 0;
    }

    auto maxElement = std::max_element(components.begin(), components.end(),
        [](const auto& a, const auto& b) {
            return a->getSize() < b->getSize();
        });
    
    return (*maxElement)->getSize();
}

int PGMimageProcessor::getSmallestSize(void) const
{
    if (components.empty()) {
        return 0;
    }

    auto minElement = std::min_element(components.begin(), components.end(),
        [](const auto& a, const auto& b) {
            return a->getSize() < b->getSize();
        });
    
    return (*minElement)->getSize();
}

void PGMimageProcessor::printComponentData(const ConnectedComponent &theComponent) const
{
    cout << "Component ID: " << theComponent.getId() <<
        ", Number of Pixels: " << theComponent.getSize() << endl;
}

void PGMimageProcessor::readPGM(const std::string& filename)
{
    ifstream ifs(filename, ios::binary);
    if (!ifs){
        cerr << "Failed top open file for read: " << filename << endl;
        return;
    }

    string line;
    ifs >> line >> ws;
    if (line != "P5"){
        cerr << "Malformed PGM file - magic is: " << line << endl;
        return;
    }

    // Skip comments
    char c = ifs.peek();
    while (c == '#') {
        getline(ifs, line);
        c = ifs.peek();
    }
    
    // Read width and height
    ifs >> width >> height;
    if (!ifs) {
        cerr << "Header not correct - unexpected image sizes found" << endl;
        return;
    }
    
    // Read maximum value
    ifs >> maxVal >> ws;
    if (maxVal != 255) {
        cerr << "Max grey level incorrect - found: " << maxVal << endl;
    }
    
    // Allocate memory for image data (2D array)
    imageData = new unsigned char*[height];
    for (int i = 0; i < height; i++) {
        imageData[i] = new unsigned char[width];
    }
    
    // Read binary data
    for (int i = 0; i < height; i++) {
        ifs.read(reinterpret_cast<char*>(imageData[i]), width);
        if (!ifs) {
            cerr << "Failed to read binary block for row " << i << endl;
            // Clean up already allocated memory if read fails
            for (int j = 0; j <= i; j++) {
                delete[] imageData[j];
            }
            delete[] imageData;
            imageData = nullptr;
            return;
        }
    }
    
    ifs.close();
}
