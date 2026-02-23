#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>

using namespace std;

// Clamps pixels to be within 0 and 255 (grayscale)
int clamp(int value)
{
    return max(0, min(255, value));             // Validates between 0 and 255
}

// Clamp coordinates for border handling
int clampCoord(int value, int low, int high) 
{
    return max(low, min(high, value));
}

// Load image from text file
vector <vector<int>> loadImage(const string& filename, int& rows, int& cols) 
{
    ifstream infile(filename);
    if (!infile) 
    {
        cerr << "Error: Cannot open input file.\n";
        exit(1);                        // Return error if there is an error with the file
    }

    // Read first two integers of the file to determine the number of rows and columns
    infile >> rows >> cols;
    vector <vector<int>> image(rows, vector<int>(cols));

    // Loop through each row and column to read pixel values, clamp is outside of 0 to 255 
    for (int i = 0; i < rows; i++) 
    {
        for (int j = 0; j < cols; j++) 
        {
            infile >> image[i][j];
            image[i][j] = clamp(image[i][j]);
        }
    }

    infile.close();
    return image;
}


// Save image to new text file
void saveImage(const string& filename, const vector<vector<int>>& image) 
{
    ofstream outfile(filename);
    if (!outfile) 
    {
        cerr << "Error: Cannot open output file.\n";
        exit(1);
    }

    int rows = image.size();
    int cols = image[0].size();

    outfile << rows << " " << cols << "\n";

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            outfile << image[i][j] << " ";
        }
        outfile << "\n";
    }

    outfile.close();
}


// Compute image statistics
void printStats(const vector<vector<int>>& image, const string& label) 
{
    int rows = image.size();
    int cols = image[0].size();

    // Initialize min and max to extreme values, and sum = 0
    int minVal = 255;
    int maxVal = 0;
    long long sum = 0;

    for (const auto& row : image) 
    {
        // Update min and max values for each pixel in the row, then sum pixel values
        for (int pixel : row) 
        {
            minVal = min(minVal, pixel);
            maxVal = max(maxVal, pixel);
            sum += pixel;
        }
    }

    double mean = static_cast<double>(sum) / (rows * cols);

    cout << label << " Statistics:\n";
    cout << "Min: \t" << minVal << endl;
    cout << "Max: \t" << maxVal << endl;
    cout << "Mean: \t" << mean << "\n\n";
}

// Apply 3x3 mean filter (each pixel becomes the average of itself and its 8 neighbors)
vector<vector<int>> meanFilter(const vector<vector<int>>& image) 
{
    int rows = image.size();
    int cols = image[0].size();

    vector<vector<int>> result(rows, vector<int>(cols));

    for (int i = 0; i < rows; i++) 
    {
        for (int j = 0; j < cols; j++) 
        {
            int sum = 0;

            // di = row offset, dj = column offset (ranges from -1 to 1)
            for (int di = -1; di <= 1; di++) 
            {
                for (int dj = -1; dj <= 1; dj++) 
                {
                    int ni = clampCoord(i + di, 0, rows - 1);       // Row
                    int nj = clampCoord(j + dj, 0, cols - 1);       // Column
                    sum += image[ni][nj];
                }
            }

            // Compute average and clamp within 0 to 255
            result[i][j] = clamp(sum / 9);
        }
    }

    return result;
}

// Apply 3x3 median filter
vector<vector<int>> medianFilter(const vector<vector<int>>& image) 
{
    int rows = image.size();
    int cols = image[0].size();
    vector<vector<int>> result(rows, vector<int>(cols));

    for (int i = 0; i < rows; i++) 
    {
        for (int j = 0; j < cols; j++) 
        {
            vector<int> neighbors;

            for (int di = -1; di <= 1; di++) 
            {
                for (int dj = -1; dj <= 1; dj++) 
                {

                    int ni = clampCoord(i + di, 0, rows - 1);
                    int nj = clampCoord(j + dj, 0, cols - 1);

                    neighbors.push_back(image[ni][nj]);     // Add pixels
                }
            }

            sort(neighbors.begin(), neighbors.end());       // Sort in ascending order
            result[i][j] = neighbors[4];                    // 5th value is the median
        }
    }

    return result;
}

int main(int argc, char* argv[]) 
{

    // Error check: Requires input, output, and filter type
    if (argc < 4) 
    {
        cout << "Invalid usage. Please enter in the following format:\n";
        cout << "denoise <input.txt> <output.txt> <filter> <iterations>\n";
        cout << "Filter options: mean, median\n";
        return 1;
    }

    string inputFile = argv[1];
    string outputFile = argv[2];
    string filterType = argv[3];
    int iterations = 1;

    // 4th argument = number of iterations
    if (argc >= 5) 
    {
        iterations = stoi(argv[4]);
        if (iterations < 1)
        {
            iterations = 1;
        }
    }

    int rows, cols;
    vector<vector<int>> image = loadImage(inputFile, rows, cols);

    // Statistics BEFORE
    printStats(image, "Before");

    for (int i = 0; i < iterations; i++) 
    {
        if (filterType == "mean") 
        {
            image = meanFilter(image);
        }
        else if (filterType == "median") 
        {
            image = medianFilter(image);
        }
        else 
        {
            cerr << "Error: Unknown filter type.\n";
            return 1;
        }
    }

    // Statistics AFTER
    printStats(image, "After");
    saveImage(outputFile, image);

    cout << "Denoising complete. Output saved to " << outputFile << endl;

    return 0;
}