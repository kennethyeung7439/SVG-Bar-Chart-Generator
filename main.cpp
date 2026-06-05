//File Name: main.cpp
//Author: Kenneth Yeung
//E-Mail Address: kyeung7@go.pasadena.edu
//Assignment: Assignment 11 Chapter 6 Programming Project 11
//Description: Program takes 4 numbers and writes SVG code
//Last Changed: March 30, 2023
#include <iostream>
#include <fstream>
#include <cstdlib>
using namespace std;

// Global constant integers for canvas width and height
const int CANVAS_WIDTH = 600;
const int CANVAS_HEIGHT = 600;

void getNumbers(int& n1, int& n2, int& n3, int& n4);
// Function that gets 4 numbers from user
// I: 4 numbers
// O: 4 numbers

void getMaxNumber(int& n1, int& n2, int& n3, int& n4, int& maxNum);
// Function that finds the maximum number from the 4 numbers inputted
// I: 4 numbers
// O: Max number

void calculateScaleRate(int& maxNum, double& scaleRate, int height = CANVAS_HEIGHT);
// Function that finds the scale rate
// I: Max number and canvas height
// O: Scale rate

void scaleNumbers(int& n1, int& n2, int& n3, int& n4, double& scaleRate);
// Function that scales the 4 numbers with scale rate
// I: Scale rate and 4 numbers
// O: Scaled numbers

void calculateBarWidth(int& padding, int& barWidth, int& totalBarWidth);
// Functions that calculates the padding and bar width
// I: Canvas width and number of bars
// O: Padding and bar width

void openOutfile(ofstream& outfile);
// Function that opens output file
// I: None
// O: None

void writeHeader (ofstream& outfile, int width = CANVAS_WIDTH, int height = CANVAS_HEIGHT);
// Function that writes the first 3 lines of the SVG code
// I: None
// O: First 3 lines of the svg code

void drawBars(ofstream& outfile, int& barWidth, int& padding, int& n1, int& n2, int& n3, int& n4, int& maxNum);
// Function that writes the SVG code to draw the bars
// I: Bar width, padding, and the scaled numbers
// O: SVG code to draw the bars

void drawLine(ofstream& outfile);
// Function that writes the SVG code to draw the line
// I: None
// O: SVG code to draw the line

void writeFooter(ofstream& outfile);
// Function that writes the footer of SVG code
// I: None
// O: Footer of SVG code

int main()
{
    int n1, n2, n3, n4, maxNum;
    int padding, barWidth, totalBarWidth;
    double scaleRate;
    char ans;
    ofstream outfile;

    // Do-while to ask if user wants to repeat
    do
    {
        // Function calls to process and calculate data
        getNumbers(n1, n2, n3, n4);
        getMaxNumber(n1, n2, n3, n4, maxNum);
        calculateScaleRate(maxNum, scaleRate, CANVAS_HEIGHT);
        scaleNumbers(n1, n2, n3, n4, scaleRate);
        calculateBarWidth(padding, barWidth, totalBarWidth);

        // Function calls to write SVG code
        openOutfile(outfile);
        writeHeader(outfile, CANVAS_WIDTH, CANVAS_HEIGHT);
        drawBars(outfile, barWidth, padding, n1, n2, n3, n4, maxNum);
        drawLine(outfile);
        writeFooter(outfile);

        cout << "Would you like to repeat program? (y/n): " << endl;
        cin >> ans;
    } while (ans == 'y' || ans == 'Y');
}

// Function that gets 4 numbers from user
void getNumbers(int& n1, int& n2, int& n3, int& n4)
{
    cout << "Please enter 4 positive numbers: " << endl;
    cin >> n1 >> n2 >> n3 >> n4;

    while (n1 < 0 || n2 < 0 || n3 < 0 || n4 < 0) // Checks to see if numbers inputted are valid
    {
        cout << "Error: Please enter 4 positive numbers: " << endl;
        cin >> n1 >> n2 >> n3 >> n4;
    }
}

// Function that finds the maximum number from the 4 numbers inputted
void getMaxNumber(int& n1, int& n2, int& n3, int& n4, int& maxNum)
{
    maxNum = n1;
    if (n2 > maxNum)
    {
        maxNum = n2;
    }
    if (n3 > maxNum)
    {
        maxNum = n3;
    }
    if (n4 > maxNum)
    {
        maxNum = n4;
    }
}

// Function that finds the scale rate
void calculateScaleRate(int& maxNum, double& scaleRate, int height)
{
    scaleRate = (double)height / maxNum;
}

// Function that scales the 4 numbers with scale rate
void scaleNumbers(int& n1, int& n2, int& n3, int& n4, double& scaleRate)
{
    n1 = n1 * scaleRate;
    n2 = n2 * scaleRate;
    n3 = n3 * scaleRate;
    n4 = n4 * scaleRate;
}

// Functions that calculates the padding and bar width
void calculateBarWidth(int& padding, int& barWidth, int& totalBarWidth)
{
    const int NUMBERS = 4;
    const double MULTIPLIER = 1.5;
    int divisor;
    divisor = NUMBERS * MULTIPLIER;
    totalBarWidth = CANVAS_WIDTH / divisor;
    padding = totalBarWidth / 3;
    barWidth = padding * 2;
}

// Function that opens output file
void openOutfile(ofstream& outfile)
{
    outfile.open("svgCode.txt");
    if (outfile.fail())
    {
        cout << "Error: Could not open output file" << endl;
        exit (-1);
    }
}

// Function that writes the first 3 lines of the SVG code
void writeHeader(ofstream& outfile, int width, int height)
{
    outfile << "<?xml version =\"1.0\" standalone=\"no\"?>\n"
               "<!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\"\n" "\"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\">\n"
               "<svg width=" << "\"" << width << "\"" <<" height=" << "\"" << height << "\"" << " xmlns=\"http://www.w3.org/2000/svg\">\n";
}

// Function that writes the SVG code to draw the bars
void drawBars(ofstream& outfile, int& barWidth, int& padding, int& n1, int& n2, int& n3, int& n4, int& maxNum)
{
    srand(time(0));
    outfile << "<rect x=\"" << padding <<  "\" y=\"" << CANVAS_HEIGHT - n1 << "\" width=\"" << barWidth << "\" height=\"" << n1 << "\" style=\"fill:rgb(" << (rand() % 256) << "," << (rand() % 256) << "," << (rand() % 256) << ");\"/>" << endl
            << "<rect x=\"" << (padding * 2) + barWidth << "\" y=\"" << CANVAS_HEIGHT - n2 << "\" width=\"" << barWidth << "\" height=\"" << n2 << "\" style=\"fill:rgb(" << (rand() % 256) << "," << (rand() % 256) << "," << (rand() % 256) << ");\"/>" << endl
            << "<rect x=\"" << (padding * 3) + (2 * barWidth) << "\" y=\"" << CANVAS_HEIGHT - n3 << "\" width=\"" << barWidth << "\" height=\"" << n3 << "\" style=\"fill:rgb(" << (rand() % 256) << "," << (rand() % 256) << "," << (rand() % 256) << ");\"/>" << endl
            << "<rect x=\"" << (padding * 4) + (3 * barWidth) << "\" y=\"" << CANVAS_HEIGHT - n4 << "\" width=\"" << barWidth << "\" height=\"" << n4 << "\" style=\"fill:rgb(" << (rand() % 256) << "," << (rand() % 256) << "," << (rand() % 256) << ");\"/>" << endl;
}

// Function that writes the SVG code to draw the line
void drawLine(ofstream& outfile)
{
    outfile << "<line x1=\"0\" y1=\"0\" x2=\"300\" y2=\"300\" style=\"stroke:purple;stroke-width:2\"/>" << endl;
}

// Function that writes the footer of SVG code
void writeFooter(ofstream& outfile)
{
    outfile << "</svg>" << endl;
    outfile.close();
}

/* Sample Run
Please enter 4 positive numbers:
-100 200 400 300
Error: Please enter 4 positive numbers:
100 200 400 300
Would you like to repeat program? (y/n):
y
Please enter 4 positive numbers:
100 300 400 200
Would you like to repeat program? (y/n):
n

Process finished with exit code 0

Output file:
<?xml version ="1.0" standalone="no"?>
<!DOCTYPE svg PUBLIC "-//W3C//DTD SVG 1.1//EN"
"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd">
<svg width="600" height="600" xmlns="http://www.w3.org/2000/svg">
<rect x="33" y="450" width="66" height="150" style="fill:rgb(216,223,159);"/>
<rect x="132" y="150" width="66" height="450" style="fill:rgb(84,11,81);"/>
<rect x="231" y="0" width="66" height="600" style="fill:rgb(113,173,209);"/>
<rect x="330" y="300" width="66" height="300" style="fill:rgb(199,241,198);"/>
<line x1="0" y1="0" x2="300" y2="300" style="stroke:purple;stroke-width:2"/>
</svg>
*/