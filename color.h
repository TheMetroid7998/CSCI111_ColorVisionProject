#ifndef CSCI111_COLORVISIONPROJECT_COLOR_H
#define CSCI111_COLORVISIONPROJECT_COLOR_H
#include <string>

using std::string;

class Color {
private:

public:
    Color();

    static const int BASE_DEC;
    static const int BASE_HEX;
    int rgb_channels[3];
    double srgb_channels[4];

    bool input_preflight(string& color_input, int& format_base);
    static string hex_to_dec(string color_input);
    bool rgb_validator(string color_input);

    void rgb_to_srgb();
    //void luminance_to_lightness(double (&srgb)[4]);

};

#endif //CSCI111_COLORVISIONPROJECT_COLOR_H
