#ifndef CSCI111_COLORVISIONPROJECT_COLOR_H
#define CSCI111_COLORVISIONPROJECT_COLOR_H
#include <string>
#include <vector>
using std::string;
using std::vector;

class Color {
private:
    static constexpr int BASE_DEC = 10;
    static constexpr int BASE_HEX = 16;
    struct WCAG{
        static double r_lum;
        static double g_lum;
        static double b_lum;
    } ;

    int rgb_channels[3];
    double srgb_channels[4];

public:
    Color();

    bool input_preflight(string& color_input, int& format_base);
    static string hex_to_dec(string color_input);
    bool rgb_validator(string color_input);
    void rgb_to_srgb();
    //void luminance_to_lightness(double (&srgb)[4]);

    vector<int> get_RGB();
    vector<double> get_SRGB();
};

#endif //CSCI111_COLORVISIONPROJECT_COLOR_H