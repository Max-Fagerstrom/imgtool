
#define STB_IMAGE_IMPLEMENTATION
#include "include/stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "include/stb_image_write.h"

#include <string>
#include <iostream>
#include <vector>

struct Color {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
};

std::vector<Color> palette;

uint32_t CheckColorEquality(Color *a, Color *b) {
    uint32_t difference = 0;
    difference += abs(a->r - b->r);
    difference += abs(a->g - b->g);
    difference += abs(a->b - b->b);
    difference += abs(a->a - b->a);
    difference /= 4;
    return difference;
}

void PushColorToPalette(Color* c) {
    for (int i = 0; i < palette.size(); i++) {
        Color currentColor = palette[i];
        uint32_t currentScore = CheckColorEquality(&currentColor, c);
        if (currentScore == 0)
            return;
    }
    palette.push_back(*c);
}

Color FindClosestInPalette(Color* c) {
    uint32_t closestScore = UINT32_MAX;
    Color closestColor = *c;
    for (int i = 0; i < palette.size(); i++) {
        Color currentColor = palette[i];
        uint32_t currentScore = CheckColorEquality(&currentColor, c);
        if (currentScore < closestScore) {
            closestScore = currentScore;
            closestColor = currentColor;
        }
    }
    return closestColor;
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cout << "use: <input file> <input palette file> <output file>" << std::endl;
        return 1;
    }

    std::string outname = argv[3];
    std::string inname = argv[1];
    std::string palettename = argv[2];

    {
        palette.clear();
        int imgX, imgY, imgC;
        unsigned char* palette = stbi_load(palettename.c_str(), &imgX, &imgY, &imgC, 4);

        if (!palette) {
            std::cout << "could not load palette file" << std::endl;
            return 1;
        }

        for (int x = 0; x < imgX; x++) {
            for (int y = 0; y < imgY; y++) {
                Color *color = (Color*)(palette + (4 * (y * imgX + x)));
                PushColorToPalette(color);
            }
        }

        stbi_image_free(palette);
    }

    int imgX, imgY, imgC;
    unsigned char* image = stbi_load(inname.c_str(), &imgX, &imgY, &imgC, 4);

    if (!image) {
        std::cout << "could not load input image" << std::endl;
        return 1;
    }

    for (int x = 0; x < imgX; x++) {
            for (int y = 0; y < imgY; y++) {
                Color *color = (Color*)(image + (4 * (y * imgX + x)));
                Color newColor = FindClosestInPalette(color);
                *color = newColor;
            }
    }

    stbi_write_png(outname.c_str(), imgX, imgY, 4, image, imgX * imgC);

    stbi_image_free(image);

    return 0;
}