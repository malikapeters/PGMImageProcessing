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
    //incomplete
}

int PGMimageProcessor::extractComponents(unsigned char threshold, int minValidSize)
{
    // incomplete
    return 0;
}

int PGMimageProcessor::filterComponentsBySize(int minSize, int maxSize)
{
    auto newEnd = std::remove_if(components.begin(), components.end(),
        [minSize, maxSize](const auto& component) {
            int size = component->getPixelCount();
            return size < minSize || size > maxSize;
        });
    
    components.erase(newEnd, components.end());
    return components.size();
}

bool PGMimageProcessor::writeComponents(const std::string &outFileName)
{
    if (components.empty() || width == 0 || height == 0) {
        cerr << "No components or invalid image dimensions" << endl;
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
    
    // Write binary data
    for (int i = 0; i < height; i++) {
        ofs.write(reinterpret_cast<char*>(outputImage[i]), width);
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

void PGMimageProcessor::readPGM(const string& filename)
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
