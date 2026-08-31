// Header! 
// .cpp first draft
//***************************************************************************
// 
// Name: Victoria Torres
// ZId:  Z2043396 
// CSCI 330 PE1
// Assignment: Two Search Algorithms
//Description: Generates two vectors and compares linear & binary search
// Due Date
//I certify that this is my own work and, where appropriate, an extension
// Of the starter code provided for the assignment.
//
//***************************************************************************
#include "twosearch.h"
#include <getopt.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>

using namespace std;
//USAGE goes at the top
static void usage(const char *a0)
{
    std::cerr << "Usage: " << a0 << " [-l rand_low] [-h rand_high] [-a a_size] [-b b_size] [-x a_seed] [-y b_seed] [-c print_cols] [-w col_width]" << std::endl;
    std::cerr << "    rand_low   = rand() low bound (default=1)" << std::endl;
    std::cerr << "    rand_high  = rand() high bound (default=1000)" << std::endl;
    std::cerr << "    a_size     = size of vector A (default=200)" << std::endl;
    std::cerr << "    b_size     = size of vector B (default=100)" << std::endl;
    std::cerr << "    a_seed     = random seed for vector A (default=1)" << std::endl;
    std::cerr << "    b_seed     = random seed for vector B (default=3)" << std::endl;
    std::cerr << "    print_cols = number of colums per line (default=16)" << std::endl;
    std::cerr << "    col_width  = printed column value width (default=4)" << std::endl;
    exit(1);
} // End of usage()
//Initialize vector with random values between lo and hi
void init_vector(vector<int> &vec, int seed, int lo, int hi)
{
    srand(seed);

    for (int i = 0; i < vec.size(); i++)
    {
        vec[i] = rand() % (hi - lo + 1) + lo;
    }
}
//Print vector in formatted columns
void print_vector(const vector<int> &v, int print_cols, int col_width)
{
    cout << "-------------------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < v.size(); i++)
    {
        if (i % print_cols == 0)
        {
            cout << "|";
        }

        cout << setw(col_width) << v[i] << " |";

        if ((i + 1) % print_cols == 0)
        {
            cout << endl;
        }
    }

    if (v.size() % print_cols != 0)
    {
        for (int i = v.size() % print_cols; i < print_cols; i++)
        {
            cout << setw(col_width) << " " << " |";
        }

        cout << endl;
    }

    cout << "-------------------------------------------------------------------------------------------------" << endl;
}

void sort_vector(vector<int> &v)
{
    sort(v.begin(), v.end());
}
// Sort vector in ascending order
int search_vector(const vector<int> &v1, const vector<int> &v2,
                  bool (*p)(const vector<int> &, int))
{
    int found = 0;

    for (int i = 0; i < v2.size(); i++)
    {
        if (p(v1, v2[i]))
        {
            found++;
        }
    }

    return found;
}

void print_stat(int found, int total)
{
    double percent = (static_cast<double>(found) / total) * 100;

    cout << "Percent of Successful Searches = "
         << fixed << setprecision(2) << percent << "%" << endl;
}
//LINEAR SEARCH
bool linear_search(const vector<int> &v, int x)
{
    return find(v.begin(), v.end(), x) != v.end();
}
//BINARY SEARCH
bool binary_search(const vector<int> &v, int x)
{
    return std::binary_search(v.begin(), v.end(), x);
}

int main(int argc, char **argv)
{
    // Default values
    int rand_low = 1;
    int rand_high = 1000;
    int a_size = 200;
    int b_size = 100;
    int a_seed = 1;
    int b_seed = 3;
    int print_cols = 16;
    int col_width = 4;

    int opt;

    // Command-line arguments
    while ((opt = getopt(argc, argv, "a:b:c:h:l:w:x:y:")) != -1)
    {
        switch (opt)
        {
        case 'a':
            a_size = std::stoi(optarg);
            break;

        case 'b':
            b_size = std::stoi(optarg);
            break;

        case 'c':
            print_cols = std::stoi(optarg);
            break;

        case 'h':
            rand_high = std::stoi(optarg);
            break;

        case 'l':
            rand_low = std::stoi(optarg);
            break;

        case 'w':
            col_width = std::stoi(optarg);
            break;

        case 'x':
            a_seed = std::stoi(optarg);
            break;

        case 'y':
            b_seed = std::stoi(optarg);
            break;

        default:
            usage(argv[0]);
        }
    }

    if (optind < argc)
    {
        usage(argv[0]);
    }

    // Create vectors A and B
    vector<int> A(a_size);
    vector<int> B(b_size);

    // Initialize vectors
    init_vector(A, a_seed, rand_low, rand_high);
    init_vector(B, b_seed, rand_low, rand_high);

    // Print A before sorting
    cout << "A vector:" << endl;
    print_vector(A, print_cols, col_width);

    // Sort A
    sort_vector(A);

    // Print A after sorting
    cout << "A vector sorted:" << endl;
    print_vector(A, print_cols, col_width);

    // Print B
    cout << "B vector:" << endl;
    print_vector(B, print_cols, col_width);

    // Linear search
    cout << "Linear Search: ";
    int found = search_vector(A, B, linear_search);
    print_stat(found, B.size());

    // Binary search
    cout << "Binary Search: ";
    found = search_vector(A, B, binary_search);
    print_stat(found, B.size());

    return 0;
}
//End