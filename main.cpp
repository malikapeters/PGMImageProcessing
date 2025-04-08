#include <iostream>
#include <string>
#include <limits>

#include "PGMimageProcessor.h"

using namespace std;

void printUsage() {
    cout << "Usage: pgm_processor <input_file.pgm> [options]" << endl;
    cout << "Options:" << endl;
    cout << "  -t <threshold>    Threshold value for binarization (0-255, default: 128)" << endl;
    cout << "  -s <min_size>     Minimum component size to extract (default: 50)" << endl;
    cout << "  -f <min> <max>    Filter components by size range" << endl;
    cout << "  -o <output_file>  Output processed image to file" << endl;
    cout << "  -i                Print information about extracted components" << endl;
    cout << "  -h                Display this help message" << endl;
}

int main(int argc, char * argv[]){
    if (argc < 2) {
        printUsage();
        return 1;
    }

    string inputFile = argv[1];
    
    // Default parameters
    unsigned char threshold = 128;
    int minSize = 50;
    int minFilter = 0;
    int maxFilter = numeric_limits<int>::max();
    string outputFile = "output.pgm";
    bool printInfo = false;
    bool doFilter = false;
    bool doOutput = false;
    
    // Parse command line arguments
    for (int i = 2; i < argc; i++) {
        string arg = argv[i];
        
        if (arg == "-t" && i + 1 < argc) {
            threshold = static_cast<unsigned char>(stoi(argv[++i]));
        } 
        else if (arg == "-s" && i + 1 < argc) {
            minSize = stoi(argv[++i]);
        } 
        else if (arg == "-f" && i + 2 < argc) {
            minFilter = stoi(argv[++i]);
            maxFilter = stoi(argv[++i]);
            doFilter = true;
        } 
        else if (arg == "-o" && i + 1 < argc) {
            outputFile = argv[++i];
            doOutput = true;
        } 
        else if (arg == "-i") {
            printInfo = true;
        } 
        else if (arg == "-h") {
            printUsage();
            return 0;
        }
    }

    try {
        // Initialize the processor with the input file
        cout << "Processing image: " << inputFile << endl;
        PGMimageProcessor processor(inputFile);
        
        // Extract components
        cout << "Extracting components with threshold=" << (int)threshold 
             << " and minimum size=" << minSize << "..." << endl;
        int count = processor.extractComponents(threshold, minSize);
        cout << "Extracted " << count << " components" << endl;
        
        // Filter components if requested
        if (doFilter && count > 0) {
            cout << "Filtering components with size range [" << minFilter << ", " << maxFilter << "]..." << endl;
            count = processor.filterComponentsBySize(minFilter, maxFilter);
            cout << "After filtering: " << count << " components remain" << endl;
        }
        
        // Print component information if requested
        if (printInfo && count > 0) {
            cout << "\nComponent Information:" << endl;
            cout << "Total components: " << processor.getComponentCount() << endl;
            cout << "Smallest component size: " << processor.getSmallestSize() << " pixels" << endl;
            cout << "Largest component size: " << processor.getLargestSize() << " pixels" << endl;
        }
        
        // Output the processed image if requested
        if (doOutput && count > 0) {
            cout << "Writing processed image to: " << outputFile << endl;
            if (processor.writeComponents(outputFile)) {
                cout << "Successfully wrote output image" << endl;
            } else {
                cerr << "Failed to write output image" << endl;
            }
        }
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}