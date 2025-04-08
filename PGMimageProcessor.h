#ifndef PGM_IMAGE_PROCESSOR_H
#define PGM_IMAGE_PROCESSOR_H

#include <vector>
#include <string>
#include <memory>
#include "ConnectedComponent.h"
#include "PGMimage.h"

class PGMimageProcessor {
    private:
        PGMimage pgmImage;             // Use PGMimage class instead of raw buffer
        int width, height;             // Keep dimensions for convenience
        std::vector<std::unique_ptr<ConnectedComponent>> components;
    
        // Helper method to find a connected component starting at (x,y)
        void findConnectedComponent(unsigned char *image, int x, int y, ConnectedComponent &component);
    
    public:
        // Constructor takes a filename and reads the image
        PGMimageProcessor(const std::string &filename);
        
        // Extract connected components from the image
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
        void printComponentData(const ConnectedComponent &theComponent) const;

        const std::vector<std::unique_ptr<ConnectedComponent>>& getComponents() const {return components;}
        
    };
    
    #endif