module;

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <iomanip>

export module UJImage;

using namespace std;

struct UJPixel {
    int intRed;
    int intGreen;
    int intBlue;
};

const int ERROR_RANGE = -1;

export class UJImage {
public:
    UJImage();
    UJImage(int intRows, int intCols);
    UJImage(const UJImage& objOriginal);
    ~UJImage();

    int getRows() const;
    int getCols() const;
    UJPixel getPixel(int intRow, int intCol) const;
    void setPixel(int intRow, int intCol, UJPixel recPixel);
    
    string toPPM() const;
    
    static const int ROWS = 2;
    static const int COLS = 2;
    static const int MIN_ROWS = 2;
    static const int MIN_COLS = 2;

private:
    void alloc(int intRows, int intCols);
    void clone(const UJImage& objOriginal);
    void dealloc();
    void enforceRange(int intValue, int intMin, int intMax) const;
    
    int _rows;
    int _cols;
    UJPixel** _image;
};

UJImage::UJImage() : UJImage(ROWS, COLS) {}

UJImage::UJImage(int intRows, int intCols) {
    alloc(intRows, intCols);
}

UJImage::UJImage(const UJImage& objOriginal)
: UJImage(objOriginal._rows, objOriginal._cols) {
    clone(objOriginal);
}

UJImage::~UJImage() {
    dealloc();
}

string UJImage::toPPM() const {
    stringstream ssPPM;
    ssPPM << "P3\n";
    ssPPM << _cols << " " << _rows << "\n";
    ssPPM << "255\n";
    
    for(int r = 0; r < _rows; r++) {
        for(int c = 0; c < _cols; c++) {
            ssPPM << setw(3) << _image[r][c].intRed << " ";
            ssPPM << setw(3) << _image[r][c].intGreen << " ";
            ssPPM << setw(3) << _image[r][c].intBlue << " ";
        }
        ssPPM << "\n";
    }
    return ssPPM.str();
}

void UJImage::alloc(int intRows, int intCols) {
    _rows = intRows;
    _cols = intCols;
    _image = new UJPixel*[_rows];
    for(int r = 0; r < _rows; r++) {
        _image[r] = new UJPixel[_cols];
        for(int c = 0; c < _cols; c++) {
            _image[r][c] = {0, 0, 0};
        }
    }
}

void UJImage::clone(const UJImage& objOriginal) {
    assert(_image != nullptr && objOriginal._image != nullptr);
    for(int r = 0; r < _rows; r++) {
        for(int c = 0; c < _cols; c++) {
            _image[r][c] = objOriginal._image[r][c];
        }
    }
}

void UJImage::dealloc() {
    assert(_image != nullptr);
    for(int r = 0; r < _rows; r++)
        delete [] _image[r];
    delete [] _image;
}

void UJImage::enforceRange(int intValue, int intMin, int intMax) const {
    if(intValue < intMin || intValue > intMax) {
        cerr << intValue << " must be in [" << intMin << ", " << intMax << "]" << endl;
        exit(ERROR_RANGE);
    }
}

int UJImage::getRows() const {
    return _rows;
}

int UJImage::getCols() const {
    return _cols;
}

UJPixel UJImage::getPixel(int intRow, int intCol) const {
    enforceRange(intRow, 0, _rows - 1);
    enforceRange(intCol, 0, _cols - 1);
    return _image[intRow][intCol];
}

void UJImage::setPixel(int intRow, int intCol, UJPixel recPixel) {
    enforceRange(intRow, 0, _rows - 1);
    enforceRange(intCol, 0, _cols - 1);
    _image[intRow][intCol] = recPixel;
}