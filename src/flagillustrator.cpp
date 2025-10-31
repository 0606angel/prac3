module;

#include <cmath>
#include <string>
#include <algorithm>

export module FlagIllustrator;

import UJImage;

using namespace std;

export enum class FlagType
{
    NIGERIA,
    JAPAN,
    AUSTRIA
};

export class FlagIllustrator
{
public:
    FlagIllustrator();
    FlagIllustrator(int intRows, int intCols);
    FlagIllustrator(const FlagIllustrator& objOriginal);
    ~FlagIllustrator();
    
    void illustrateFlag(FlagType flagType);
    string toPPM() const;
    
    static constexpr int DEFAULT_ROWS = 550;
    static constexpr int DEFAULT_COLS = 400;

private:
    void drawNigeriaFlag();
    void drawJapanFlag();
    void drawAustriaFlag();
    
    UJImage* _image;
};

FlagIllustrator::FlagIllustrator(int intRows, int intCols)
{
    _image = new UJImage(intRows, intCols);
}

FlagIllustrator::FlagIllustrator()
: FlagIllustrator(DEFAULT_ROWS, DEFAULT_COLS)
{
}

FlagIllustrator::FlagIllustrator(const FlagIllustrator& objOriginal)
: FlagIllustrator(objOriginal._image->getRows(), objOriginal._image->getCols())
{
    for(int r = 0; r < objOriginal._image->getRows(); r++)
    {
        for(int c = 0; c < objOriginal._image->getCols(); c++)
        {
            _image->setPixel(r, c, objOriginal._image->getPixel(r, c));
        }
    }
}

FlagIllustrator::~FlagIllustrator()
{
    delete _image;
}

void FlagIllustrator::illustrateFlag(FlagType flagType)
{
    switch(flagType)
    {
        case FlagType::NIGERIA:
            drawNigeriaFlag();
            break;
        case FlagType::JAPAN:
            drawJapanFlag();
            break;
        case FlagType::AUSTRIA:
            drawAustriaFlag();
            break;
    }
}

string FlagIllustrator::toPPM() const
{
    return _image->toPPM();
}

void FlagIllustrator::drawNigeriaFlag()
{
    int width = _image->getCols();
    int height = _image->getRows();
    int third = width / 3;
    
    for(int r = 0; r < height; r++) {
        for(int c = 0; c < width; c++) {
            if(c < third) {
                _image->setPixel(r, c, {0, 135, 81}); // Green
            } else if(c > 2 * third) {
                _image->setPixel(r, c, {0, 135, 81}); // Green
            } else {
                _image->setPixel(r, c, {255, 255, 255}); // White
            }
        }
    }
}

void FlagIllustrator::drawJapanFlag()
{
    int width = _image->getCols();
    int height = _image->getRows();
    int centerX = width / 2;
    int centerY = height / 2;
    int radius = min(width, height) / 3;
    
    // White background
    for(int r = 0; r < height; r++) {
        for(int c = 0; c < width; c++) {
            _image->setPixel(r, c, {255, 255, 255});
        }
    }
    
    // Red circle
    for(int r = 0; r < height; r++) {
        for(int c = 0; c < width; c++) {
            double dx = c - centerX;
            double dy = r - centerY;
            if(dx*dx + dy*dy <= radius*radius) {
                _image->setPixel(r, c, {188, 0, 45});
            }
        }
    }
}

void FlagIllustrator::drawAustriaFlag()
{
    int height = _image->getRows();
    int bandHeight = height / 3;
    
    for(int r = 0; r < height; r++) {
        for(int c = 0; c < _image->getCols(); c++) {
            if(r < bandHeight) {
                _image->setPixel(r, c, {236, 28, 36}); // Red
            } else if(r < 2 * bandHeight) {
                _image->setPixel(r, c, {255, 255, 255}); // White
            } else {
                _image->setPixel(r, c, {236, 28, 36}); // Red
            }
        }
    }
}