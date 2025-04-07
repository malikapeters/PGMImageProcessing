#include "PGMimageProcessor.h"

PGMimageProcessor::PGMimageProcessor(const std::string &filename)
{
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
