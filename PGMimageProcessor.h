#ifndef PGM_IMAGE_PROCESSOR_H
#define PGM_IMAGE_PROCESSOR_H

#include <vector>
#include <string>
#include <memory>
#include "ConnectedComponent.h"

class PGMimageProcessor {
    private:
        unsigned char ** imageData;
        int width, height;
        int maxVal;
        std::vector< std::unique_ptr<ConnectedComponent>> components;
    public:
};

#endif