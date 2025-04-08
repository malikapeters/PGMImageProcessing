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
        PGMimageProcessor(const std::string & filename);
        ~PGMimageProcessor() = default;

        PGMimageProcessor(const PGMimageProcessor & other) = delete;
        PGMimageProcessor & operator=(const PGMimageProcessor & other) = delete;

        PGMimageProcessor(PGMimageProcessor && other) noexcept = default;
        PGMimageProcessor & operator=(PGMimageProcessor && other) noexcept = default;

        void findConnectedComponent(unsigned char **image, int x, int y, ConnectedComponent &component);

        /* process the input image to extract all the connected components,
        based on the supplied threshold (0...255) and excluding any components 
        of less than the minValidSize. The final number of components that
        you store in your container (after discarding undersized one) 
        must be returned.
        */
        int extractComponents(unsigned char threshold, int minValidSize);

        /* iterate - with an iterator - though your container of connected 
        components and filter out (remove) all the components which do not 
        obey the size criteria, [minSize, maxSize] passed as
        arguments. The number remaining after this operation should be
        returned. NOTE: minSize need not be the minValidSize above – you can 
        choose to keep ANY range of sizes after initial processing. These are 
        logically distinct operations and a user of your API may want this. 
        */
        int filterComponentsBySize(int minSize, int maxSize);

        /* create a new PGM file which contains all available components 
        (255=component pixel, 0 otherwise) and write this to outFileName as a 
        valid PGM. the return value indicates success of operation
        */
        bool writeComponents(const std::string & outFileName);

        // return number of components 
        int getComponentCount(void) const;

        // return number of pixels in largest component
        int getLargestSize(void) const;

        // return number of pixels in smallest component 
        int getSmallestSize(void) const;

        /* print the data for a component to std::cout 
        see ConnectedComponent class;
        print out to std::cout: component ID, number of pixels
        */
        void printComponentData(const ConnectedComponent & theComponent) const;
        
        void readPGM(const std::string& filename);
};

#endif