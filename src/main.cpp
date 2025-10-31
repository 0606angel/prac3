#include <iostream>
#include <fstream>

import FlagIllustrator;

using namespace std;

int main() {
    const int width = 550;
    const int height = 400;
    
    FlagIllustrator illustrator(width, height);
    
    // Generate all three flags
    illustrator.illustrateFlag(FlagType::NIGERIA);
    ofstream nigeriaFile("nigeria.ppm");
    nigeriaFile << illustrator.toPPM();
    nigeriaFile.close();
    
    illustrator.illustrateFlag(FlagType::JAPAN);
    ofstream japanFile("japan.ppm");
    japanFile << illustrator.toPPM();
    japanFile.close();
    
    illustrator.illustrateFlag(FlagType::AUSTRIA);
    ofstream austriaFile("austria.ppm");
    austriaFile << illustrator.toPPM();
    austriaFile.close();
    
    cout << "Flag images created successfully:\n";
    cout << "- nigeria.ppm\n- japan.ppm\n- austria.ppm\n";
    
    return 0;
}