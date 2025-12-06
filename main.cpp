#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <algorithm>
#include <vector>

#include "stb_image_write.h"

int main() {

    int inputWidth, inputHeight, inputChannels;

    std::cout<<"Loading data"<<std::endl;
    unsigned char* data = stbi_load("Europe.png", &inputWidth, &inputHeight, &inputChannels, 0);

    if (!data) {
        std::cout << "Failed to load image: " << stbi_failure_reason() << "\n";
        return 1;
    }

    if (inputWidth!=inputHeight) {
        std::cout<<"Image not square\n";
        stbi_image_free(data);
        return 1;
    }

    if ( (inputWidth & (inputWidth-1)) != 0 ) {
        std::cout <<"Dimension not power of two\n";
        stbi_image_free(data);
        return 1;
    }

    int tileSize = 512;
    int nTiles = inputWidth/tileSize;
    std::vector<unsigned char> inputData(inputHeight*inputWidth*inputChannels);

    for (int i = 0; i < inputData.size(); ++i)
        inputData[i] = data[i];

    stbi_image_free(data);

    std::cout<<"Scaling and creating tiles"<<std::endl;
    int zoomLvl=0;
    while(inputWidth>=tileSize) {
        std::cout<<"Zoom level: "<<zoomLvl<<std::endl;

        for (int i = 0; i < nTiles; i++) {
            for (int j = 0; j < nTiles; j++) {
                std::vector<unsigned char> tileData(tileSize*tileSize*inputChannels);
                for (int y = 0; y < tileSize; y++) {
                    for (int x = 0; x < tileSize; x++) {
                        for (int c = 0; c < inputChannels; c++) {
                            int iTileData = (y*tileSize+x)*inputChannels+c;
                            int iSource = ((y+tileSize*i)*inputWidth+(x+tileSize*j))*inputChannels+c;
                            tileData[iTileData] = inputData[iSource];
                        }
                    }
                }

                std::string name = "tile_"+std::to_string(zoomLvl)+"_"+std::to_string(i)+"_"+std::to_string(j)+".png";

                std::cout<<"Saving "<<name<<std::endl;
                stbi_write_png(name.c_str(), tileSize, tileSize, inputChannels, tileData.data(),tileSize*inputChannels);
                std::cout<<"Saved PNG"<<std::endl;
            }
        }

        if (inputWidth>tileSize) {
            int newWidth=inputWidth/2, newHeight=inputHeight/2;
            zoomLvl++;
            std::cout<<"Scaling to level "<<zoomLvl<<" : " <<newWidth<<" x "<<newHeight<<std::endl;
            std::vector<unsigned char> scaledData(newWidth*newHeight*inputChannels);

            for (int x = 0; x < newWidth; ++x) {
                for (int y = 0; y < newHeight; ++y) {
                    for (int c = 0; c < inputChannels; ++c) {
                        int iNew = ((y)*newWidth+(x))*inputChannels+c;

                        int iOld0 = ((y*2)  *inputWidth+(x*2))  *inputChannels+c;
                        int iOld1 = ((y*2+1)*inputWidth+(x*2))  *inputChannels+c;
                        int iOld2 = ((y*2)  *inputWidth+(x*2+1))*inputChannels+c;
                        int iOld3 = ((y*2+1)*inputWidth+(x*2+1))*inputChannels+c;

                        scaledData[iNew]=static_cast<unsigned char>((inputData[iOld0] + inputData[iOld1] + inputData[iOld2] + inputData[iOld3]) * 0.25);
                    }
                }
            }
            std::cout<<"Saving"<<std::endl;
            stbi_write_png(("scaled"+std::to_string(zoomLvl)+".png").c_str(), newWidth, newHeight, inputChannels, scaledData.data(),newWidth*inputChannels);
            std::cout<<"Saved"<<std::endl;
            inputWidth=newWidth;
            inputHeight=newHeight;
            inputData=scaledData;
            nTiles/=2;
        }
    }

/*
    */

    return 0;
}