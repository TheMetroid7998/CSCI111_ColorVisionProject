// Author: Jaz Salazar
// See dev branch for additional documentation.
#include "color.h"
#include <iostream>
#include <vector>
#include <limits>
#include <fstream>
#include <filesystem>
#include <ctime>
using namespace std;

bool file_preflight(bool& file_io, const filesystem::path& file_path);
double contrast_calculator(vector<Color> &colors);
void output_report (bool file_io, vector<Color> colors, double contrast_score);

const filesystem::path DEFAULT_FILE_PATH ("../colors.txt");
static constexpr int COLOR_VECTOR_LIMIT = 10;
static constexpr int BASE_DEC = 10;
static constexpr int BASE_HEX = 16;
static int COLOR_VECTOR_SIZE = -1; // initialized to an invalid choice; should be equal to colors.size() when set
static struct {
    double lvl_AAA = 7.0;
    double lvl_AA = 4.5;
    double r_lum = 0.2126;
    double g_lum = 0.7152;
    double b_lum = 0.0722;
} WCAG;

int main() {
    cout << "\nThis program will evaluate up to " << COLOR_VECTOR_LIMIT << " colors based on WCAG 2.x.\n";

    do {
        cout << "Enter how many colors you will evaluate:\n";
        cin >> COLOR_VECTOR_SIZE;
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // only accept first int chars
        if (COLOR_VECTOR_SIZE <= 1 || COLOR_VECTOR_SIZE > COLOR_VECTOR_LIMIT) {
            cout << "[WARNING] You must enter an integer larger than 1 (current limit is 10 colors).\n";
        }
    } while (COLOR_VECTOR_SIZE < 2 || COLOR_VECTOR_SIZE > COLOR_VECTOR_LIMIT);

    vector<Color> colors;
    for (int i = 0; i < COLOR_VECTOR_SIZE; i++) {
        colors.emplace_back(); // Creates a color object directly in the colors vector
        // COLOR_VECTOR_SIZE should be equal to colors.size()
    }

    bool file_io;
    ifstream user_color_file; // Creates file object but does not open anything before user choice
    if (file_preflight(file_io, DEFAULT_FILE_PATH)) {
        user_color_file.open(DEFAULT_FILE_PATH);
    } else {
        cout << "RGB colors must be three integers separated by whitespaces and between 0-255.\n"
                "HEX colors must be in six digit format (optionally with '#' or '0x' prefixes).\n"
                "Examples: '157 34 53', '0 0 0', '0x9D2235', '#75787b'\n\n";
    }

    string color_input;
    for (int i = 0; i < COLOR_VECTOR_SIZE; i++) {
        bool valid_color_format = false;
        int format_base = 0; // initialized here so that it's reset with each loop
        color_input.clear(); // clear color input string
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear input buffer

        do {
            if (file_io) {
                if (!user_color_file.eof()) { // check if at end of file
                    getline(user_color_file, color_input);
                    cout << "Read color '" << color_input << "' from file " << DEFAULT_FILE_PATH << ".\n" << endl;
                } else {
                    cout << "[WARNING] Reached end of file. Could not read additional colors from file" << DEFAULT_FILE_PATH << ".\n";
                    char eof_choice;
                    do {
                        cout << "Continue and fall back to manual CLI input [Y/N]?\n";
                        cin >> eof_choice;
                        if (eof_choice == 'Y' || eof_choice == 'y') {
                            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear input buffer
                            file_io = false;
                            valid_color_format = false;
                        } else if (eof_choice == 'N' || eof_choice == 'n') {
                            exit (4);
                        } else {
                            cout << "Please make a valid choice ['Y' or 'N'].\n";
                        }
                    } while (eof_choice != 'y' || eof_choice != 'Y' || eof_choice != 'n' || eof_choice != 'N');
                }
            } else {
                cout << "Enter color values in RGB or HEX format for Color " << i+1 << " of " << COLOR_VECTOR_SIZE << ":" << endl;
                getline(cin, color_input);
                //cout << "[DEBUG] Printing 'color_input' in 'main'...\n" << color_input << "\n";
                if (!cin) {
                    cout << "[ERROR]: 'std::cin' failed!\n";
                    exit(4);
                }
                //cout << "[DEBUG] REprinting 'color_input' in 'main'...\n" << color_input << "\n";
            }

            // only run conversion and validation if input preflight checks pass
            if (colors[i].input_preflight(color_input,format_base)) {
                if (format_base == BASE_HEX) {
                    string hex_converted = Color::hex_to_dec(color_input);
                    valid_color_format = colors[i].rgb_validator(hex_converted);
                } else if (format_base == BASE_DEC) {
                    valid_color_format = colors[i].rgb_validator(color_input);
                } else {
                    cout << "[ERROR]: Input format could not be determined!\n";
                    cout << "[DEBUG] The value of 'input_base' is invalid.\n";
                    valid_color_format = false; // asserts state, skips past invalid file entries or retries user input
                }
            }
            if (!valid_color_format) {
                cout << "\n[WARNING] Invalid input. Please try again or edit your file.\n";
                cout << "[INFO] Examples of valid input: '157 34 53', '0 0 0', '0x9D2235', '#75787B'\n";
            }
        } while (!valid_color_format); // should avoid incrementing color vector index unless checks succeed
    }

    cout << "\n[INFO] You have selected the following colors: ";
    for (int i = 0; i < COLOR_VECTOR_SIZE; i++) {
        if (i == COLOR_VECTOR_SIZE - 1) { // else colors.size() -1
            cout << colors[i].rgb_channels[0] << " " << colors[i].rgb_channels[1] << " " << colors[i].rgb_channels[2] << "\n";
        } else {
            cout << colors[i].rgb_channels[0] << " " << colors[i].rgb_channels[1] << " " << colors[i].rgb_channels[2] << " and ";
        }
    }

    double contrast_score = contrast_calculator(colors);
    cout << "Contrast Ratio: " << contrast_score << ":1\n";
    // contrast score goes from 1:1 to 21:1

    if (contrast_score >= WCAG.lvl_AAA) { // contrast greater than 7:1
        cout << "\nThese colors have a good amount of contrast.\n";
    } else if (contrast_score >= WCAG.lvl_AA && contrast_score < WCAG.lvl_AAA) { // contrast between 4.5:1 & 7:1
        cout << "\nThese colors have a decent amount of contrast.\n";
    } else { //contrast score < 4.5
        cout << "\nThese colors have very low contrast. You should pick some better colors.\n";
    }

    if (file_io) { // only creates report when reading from file because I said so that's why
        user_color_file.close();
        output_report(file_io, colors, contrast_score);
    }
    return 0;
}

bool file_preflight(bool& file_io, const filesystem::path& file_path) {
    // file_path = DEFAULT_FILE_PATH (for now)
    char io_choice;
    do {
        cout << "Will you read your colors from a file [Y/N]?\n";
        cin >> io_choice;
        if (io_choice == 'Y' || io_choice == 'y') {
            file_io = true;
            cout << "Colors must be entered in a text document named 'colors.txt' in the root directory.\n"
                    "Currently, only the first ten colors found will be read from the file due to budget cuts." << endl;
        } else if (io_choice == 'N' || io_choice == 'n') {
            file_io = false;
            return false;
        } else {
            cout << "Please make a valid choice ['Y' or 'N'].\n";
        }
    } while (io_choice != 'y' || io_choice != 'Y' || io_choice != 'n' || io_choice != 'N');

    /*
    // save custom paths for later
    if (file_io) {
        io_choice = 'X';
        filesystem::path user_file_path;

        cout << "Is your file located at " << file_path << " [Y/N]?\n";
        if (io_choice == 'N' || io_choice == 'n') {
            while (file_path.empty() || file_path == "\"../colors.txt\"") {
                cin >> user_file_path;
            }
            user_file_path = file_path;
        } else if (io_choice == 'Y' || io_choice == 'y') {
            return true;
        } else {
            cout << "Please make a valid choice ['Y' or 'N'].\n";
        }
    }
    */

    if (file_io) {

        if (!filesystem::exists(file_path)) { // Check if file exists
            cout << "[ERROR] A readable file was not found at  " << file_path << "!\n";
            return false;
        }

        if (filesystem::file_size(file_path) == 0) { // Check if file is not empty
            cout << "[ERROR] The file found at " << file_path << " contains no data!\n ";
            return false;
        }

        return true;
    } else {
        return false;
    }
}

// Source: https://www.w3.org/WAI/GL/wiki/Relative_luminance, https://adamjberkowitz.com/blog/post/how-to-calculate-color-contrast
double contrast_calculator(vector<Color> &colors) {
    // Converts RGB values to sRGB for each color
    for (Color &color : colors) {
        color.rgb_to_srgb();
    }
    // Calculates relative luminance for each color
    for (Color &color : colors) {
        color.srgb_channels[3] = (color.srgb_channels[0] * WCAG.r_lum) + (color.srgb_channels[1] * WCAG.g_lum) + (color.srgb_channels[2] * WCAG.b_lum);
    }

    // TODO: Make a proper contrast calculation
    // This is just a basic implementation that calculates the maximum possible contrast in the colors provided
    double color_contrast = (max(colors[0].srgb_channels[3], colors[COLOR_VECTOR_SIZE].srgb_channels[3]) + 0.05) / (min(colors[0].srgb_channels[3], colors[COLOR_VECTOR_SIZE].srgb_channels[3]) + 0.05);

    return color_contrast;
}

void output_report (const bool file_io, const vector<Color> &colors, double contrast_score) {
    filesystem::path report_path("../report.txt");
    ofstream report(report_path);

    // Create correct header
    if (!filesystem::exists(report_path)) { // Check if file exists for top header
        report << string(50,'=') << "\n   CSCI-111 Color Vision Project Output Report   \n" << string(50,'=') << "\n\n";
    } else {
        if (filesystem::file_size(report_path) != 0) { // Check if file is not empty
            report << "\n\n";
        } else {
            report << string(50,'=') << "\n   CSCI-111 Color Vision Project Output Report   \n" << string(50,'=') << "\n\n";
        }
    }

    time_t timestamp;
    time(&timestamp);
    report << "Report generated at: " << ctime(&timestamp) << "\n";

    if (file_io) {
        report << "Input method: FILE\n";
    } else {
        report << "Input method: CLI\n";
    }

    report << "Colors evaluated (RGB): ";
    for (int i = 0; i < COLOR_VECTOR_SIZE; i++) {
        if (i == COLOR_VECTOR_SIZE - 1) {
            report << colors[i].rgb_channels[0] << " " << colors[i].rgb_channels[1] << " " << colors[i].rgb_channels[2] << "\n";
        } else if (i % 5 == 0) { // goes to newline every 5 colors
            report << colors[i].rgb_channels[0] << " " << colors[i].rgb_channels[1] << " " << colors[i].rgb_channels[2] << " and" << "\n                        ";
        } else {
            report << colors[i].rgb_channels[0] << " " << colors[i].rgb_channels[1] << " " << colors[i].rgb_channels[2] << " and ";
        }
    }

    report << "Contrast evaluation: " << contrast_score << ":1\n";
    //report << "(Contrast ratios range from 1:1 to 21:1, higher ratios indicate higher contrast and generally better visibility.)\n\n";

    cout << "A report has been generated at " << report_path << endl;
    report.close();
}