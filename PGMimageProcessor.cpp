#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

#include "PGMimageProcessor.h"

using namespace std;

PGMimageProcessor::PGMimageProcessor(const std::string &filename)
    : imageData(nullptr), width(0), height(0), maxVal(0) {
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
        while (getline(ifs, line)){
            //cout << line << endl;
            if (line[0] != '#') break;
        }
        istringstream iss(line);
        iss >> width >> height;
        //cout << "width, height = (" << width << "," << height << ")\n";

        if (!iss){
            cerr << "Header not correct - unexpected image sizes found: " << line << endl;
            return;
        }
        int maxChan = 0;
        ifs >> maxChan >> ws;
        if (maxChan != 255){
            cerr << "Max grey level incorect - found: " << maxChan << endl;
        }
        // start of binary block

        imageData = new unsigned char*[width * height];
        ifs.read(reinterpret_cast<char*>(imageData), width * height);

        if (!ifs){
            cerr << "Failed to read binary block - read\n";
        }

        ifs.close();
}

PGMimageProcessor::PGMimageProcessor(const PGMimageProcessor &other)
{
}

PGMimageProcessor::PGMimageProcessor(PGMimageProcessor &&other) noexcept
{
}

PGMimageProcessor &PGMimageProcessor::operator=(const PGMimageProcessor &other)
{
    // TODO: insert return statement here
}

PGMimageProcessor &PGMimageProcessor::operator=(PGMimageProcessor &&other) noexcept
{
    // TODO: insert return statement here
}

PGMimageProcessor::~PGMimageProcessor()
{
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
    return 0;
}

int PGMimageProcessor::getLargestSize(void) const
{
    return 0;
}

int PGMimageProcessor::getSmallestSize(void) const
{
    return 0;
}

void PGMimageProcessor::printComponentData(const ConnectedComponent &theComponent) const
{
}

void PGMimageProcessor::readPGM(const string & filename){

}
