#include "color.h"
#include <sstream>
#include <cmath>
#include <string>

// TODO: Remove debug output, iostream, cout, etc.
#include <iostream>
using std::cout;

const int Color::BASE_DEC = 10;
const int Color::BASE_HEX = 16;

Color::Color(): rgb_channels(), srgb_channels() {
    rgb_channels[3] = {0};
    srgb_channels[4] = {0};
}

bool Color::input_preflight(string& color_input, int& format_base) {
    //cout << "[DEBUG] Attempting input preflight checks...\n";
    //cout << "[DEBUG] Printing 'color_input' in 'input_preflight'...\n" << color_input << "\n";

    // remove leading spaces
    while (!color_input.empty() && isspace(color_input.front())) {
        color_input.erase(0, 1);
    }
    // remove trailing spaces
    while (!color_input.empty() && isspace(color_input.back())) {
        color_input.pop_back();
    }

    //cout << "[DEBUG] Removed leading and trailing spaces.\n";
    //cout << "[DEBUG] REprinting 'color_input'...\n" << color_input << "\n";

    // check if string is empty
    // do this AFTER removing leading/trailing spaces in case of stupid user
    if (color_input.empty()) {
        cout << "[DEBUG] PROBLEM: 'color_input' is empty after removing extra spaces.\n";
        return false;
    }

    // check if string is long enough to hold a minimum valid RGB triad or HEX string
    // HEX has to have at least 6 chars, DEC could technically fit in 5 chars
    if (color_input.size() < 5) {
        cout << "[DEBUG] PROBLEM: 'color_input' size is less than 5 after removing spaces.\n";
        return false;
    }
    // cout << "[DEBUG] Inital input preflight checks passed.\n";

    //cout << "[DEBUG] Attempting removal of HEX prefixes...\n";

    // remove hexadecimal prefixes if they exist
    if (!color_input.empty() && color_input.front() == '#' ) {
        color_input.erase(0, 1);
    } else if (color_input.size() > 2 && color_input[0] == '0' && (color_input[1] == 'x' || color_input[1] == 'X') ) {
        color_input.erase(0,2);
    }
    //cout << "[DEBUG] HEX prefixes removed.\n";

    // Check for potential valid HEX input based on length after trimming
    //cout << "[DEBUG] Attempting basic HEX input checks...\n";
    bool valid_hex = (color_input.size() == 6);
    if (valid_hex) {
        for (char c : color_input) {
            if (!isxdigit(c)) {
                valid_hex = false;
                break;
            }
        }
    }
    //cout << "[DEBUG] HEX input checks succeeded.\n";

    if (valid_hex) {
        // Since we have validated it as HEX, convert all alphabetical characters to uppercase
        // This makes it easier to handle the conversion from HEX to DEC later
        for (char& c : color_input) {
            c = (char)toupper(c);
        }
        format_base = BASE_HEX; // already checked above. applying confirmation here to skip DEC if needed
        //cout << "[DEBUG] Input base determined as HEX!\n";
    }
    else {
        for (char c : color_input) {
            if (!isdigit(c) && !isspace(c)) {
                cout << "[DEBUG] PROBLEM: Invalid HEX or DEC input!.\n";
                return false;
            }
        }
        format_base = BASE_DEC;
        //cout << "[DEBUG] Input base determined as DEC!.\n";
        // if it's not HEX and all chars are valid (not counting syntax), then it must be DEC
    }
    cout << "\n[DEBUG] INPUT PREFLIGHT FUNCTION SUCCESS.\n";
    //cout << "[DEBUG] Printing 'color_input'...\n" << color_input << "\n\n";
    return true;
}

// SOURCE DISCLAIMER: This code was adapted from https://www.geeksforgeeks.org/cpp/convert-hexadecimal-to-decimal-in-cpp/
string Color::hex_to_dec(const string color_input) { // Don't make it a reference, it is read-only here.
    //cout << "[DEBUG] Beginning hex to dec conversion.\n";
    string converted_output;

    string rgb_hex[3];
    for (int c = 0; c < 6; c+=2) {
        rgb_hex[c/2] += color_input[c];
        rgb_hex[c/2] += color_input[c+1];
    }

    for (int i = 0; i <= 2; i++){
        string hex_val;
        hex_val = rgb_hex[i]; // writes the hex pair at the iteration index to hex_val

        int dec_val = 0;
        for (int j = 1, base = 1; j >= 0; j--, base += 15) {
            int digit = 0;

            // HEX input was already converted to uppercase alphanumeric in 'preflight'
            if (hex_val[j] >= '0' && hex_val[j] <= '9') {
                // Comparison works bc C++ compares ASCII codes, which are sequential
                digit = hex_val[j] - '0';
                // ASCII character codes are offset by 48, which corresponds to the character '0'
                // Subtracting the ASCII character code offset gives the numerical integer value
            } else if (hex_val[j] >= 'A' && hex_val[j] <= 'F') {
                digit = hex_val[j] - 'A' + 10;
                // Subtracts offset of 65 for 'A' and corrects offset to 55
                // Easier to figure out than `digit = hex_val[j] - '7'`
            }
            dec_val += digit * base;
        }

        string dec_str = std::to_string(dec_val);
        converted_output.append(dec_str);
        //cout << "[DEBUG] Converted " << i << " of 3 HEX pairs (" << rgb_hex[i] << " --> " << dec_val << ")\n";
        if (i != 2) { // for every loop except the final one, add a space to separate the converted triads
            converted_output.append(" ");
        }
    }
    cout << "[DEBUG] HEX TO DEC FUNCTION SUCCESS.\n";
    return converted_output;
}

bool Color::rgb_validator(const string color_input) {
    //cout << "[DEBUG] Beginning RGB Validation...\n";
    std::stringstream rgb(color_input);
    int r, g, b;

    // Require 3 valid integers, fails if at least 3 integers cannot be parsed from input stringstream
    if (!(rgb >> r >> g >> b)) {
        cout << "[DEBUG] RGB integer checks failed!\nReason: integers could not be parsed.\n";
        return false;
    }

    /* newer version that I haven't tested extensively yet.
    rgb >> r >> g >> b >> ws;
    if (!rgb.eof()) {
        return false;
    } */

    // Reject values outside 0-255
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        cout << "[DEBUG] RGB integer checks failed!\nReason: an integer(s) fell outside 0 - 255 range.\n";
        return false;
    }

    // Reject extraneous input beyond 3 integers
    string extra;
    if (rgb >> extra) {
        cout << "[DEBUG] RGB checks failed!\nReason: extraneous data after rgb int parsing.\n";
        return false;
    }

    rgb_channels[0] = r;
    rgb_channels[1] = g;
    rgb_channels[2] = b;
    cout << "[DEBUG] RGB VALIDATION SUCCESS.\n";
    return true;
}

// Source: https://www.w3.org/WAI/GL/wiki/Relative_luminance, https://adamjberkowitz.com/blog/post/how-to-calculate-color-contrast
void Color::rgb_to_srgb() {
    // j = the channel of the individual color --> Red (0), Green (1), or Blue (2)
    for (int j = 0; j < 3; j++) {
        double k = rgb_channels[j] / 255.0;
        if (k <= 0.03928) {
            srgb_channels[j] = k / 12.92;
        } else {
            srgb_channels[j] = pow(((k + 0.055) / 1.055), 2.4);
        }
    }
}

/*
// source: https://stackoverflow.com/a/56678483
void Color::luminance_to_lightness(double (&srgb)[4]) {
    double l = srgb[3]; // remember that srgb[3] references the 4th spot!
    if (l <= (216.0/24389.0)) {
        srgb[3] = l * (24389.0/27.0);
    } else {
        srgb[3] = pow(l, (1/3)) * 116 - 16;
    }
} */

