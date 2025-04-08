#include "PGMimage.h"

// Set image data from existing buffer
void PGMimage::setImageData(unsigned char* data, int wd, int ht) {
    // Clean up existing buffer if any
    if (buffer) {
        delete[] buffer;
    }
    
    // Set new dimensions
    width = wd;
    height = ht;
    
    // Allocate new buffer
    buffer = new unsigned char[width * height];
    
    // Copy data to our buffer
    for (int i = 0; i < width * height; i++) {
        buffer[i] = data[i];
    }
}

// Read PGM image from file
void PGMimage::read(const std::string& fileName) {
    std::ifstream inFile(fileName, std::ios::binary);
    
    if (!inFile) {
        throw std::runtime_error("Could not open file: " + fileName);
    }
    
    // Read header
    std::string line, magicNumber;
    std::getline(inFile, magicNumber);
    
    // Check if it's a valid PGM file (P5 format)
    if (magicNumber != "P5") {
        throw std::runtime_error("Invalid PGM file format. Only P5 (binary) format is supported.");
    }
    
    // Skip comments
    do {
        std::getline(inFile, line);
    } while (line[0] == '#');
    
    // Parse width and height
    std::istringstream iss(line);
    iss >> width >> height;
    
    // Read maximum value (usually 255)
    int maxVal;
    inFile >> maxVal;
    
    // Skip one whitespace character after maxVal
    inFile.get();
    
    // Clean up any existing buffer
    if (buffer) {
        delete[] buffer;
    }
    
    // Allocate new buffer
    buffer = new unsigned char[width * height];
    
    // Read pixel data
    inFile.read(reinterpret_cast<char*>(buffer), width * height);
    
    if (inFile.fail()) {
        delete[] buffer;
        buffer = nullptr;
        width = height = 0;
        throw std::runtime_error("Error reading image data from file: " + fileName);
    }
    
    inFile.close();
}

// Write PGM image to file
void PGMimage::write(const std::string& fileName) {
    if (!buffer || width <= 0 || height <= 0) {
        throw std::runtime_error("Cannot write empty image.");
    }
    
    std::ofstream outFile(fileName, std::ios::binary);
    
    if (!outFile) {
        throw std::runtime_error("Could not open file for writing: " + fileName);
    }
    
    // Write header
    outFile << "P5\n";
    outFile << "# Created with PGMimage class\n";
    outFile << width << " " << height << "\n";
    outFile << "255\n";  // Maximum value for grayscale
    
    // Write pixel data
    outFile.write(reinterpret_cast<char*>(buffer), width * height);
    
    if (outFile.fail()) {
        throw std::runtime_error("Error writing image data to file: " + fileName);
    }
    
    outFile.close();
}