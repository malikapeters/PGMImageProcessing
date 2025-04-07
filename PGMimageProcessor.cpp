#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <queue>
#include <limits>
#include <algorithm>

#include "PGMimageProcessor.h"

using namespace std;

PGMimageProcessor::PGMimageProcessor(const std::string &filename)
    : imageData(nullptr), width(0), height(0), maxVal(0) {
        readPGM(filename);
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
    // TODO: insert return statement here
}

PGMimageProcessor& PGMimageProcessor::operator=(PGMimageProcessor &&other) noexcept
{
    // TODO: insert return statement here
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

int PGMimageProcessor::extractComponents(unsigned char threshold, int minValidSize)
{
    return 0;
}

int PGMimageProcessor::filterComponentsBySize(int minSize, int maxSize)
{
    return 0;
}

bool PGMimageProcessor::writeComponents(const std::string &outFileName)
{
    return false;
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

    // get biggest component
}

int PGMimageProcessor::getSmallestSize(void) const
{
    if (components.empty()) {
        return 0;
    }

    // get smallest component
}

void PGMimageProcessor::printComponentData(const ConnectedComponent &theComponent) const
{
    cout << "Component ID: " << theComponent.getId() <<
        ", Number of Pixels: " << theComponent.getSize() << endl;
}

void PGMimageProcessor::readPGM(const string & filename){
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
