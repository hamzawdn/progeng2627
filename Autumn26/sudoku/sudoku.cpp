#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>

// in this program we are going to represent the sudoku as a one dimensional vector
// linearised by row, for instance the 4x4 sudoku: 
// 1 2 3 4
// 4 1 2 76
// 4 4 4 1
// 9 4 1 -7
// will be represented as: 
// 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7

// function twod_to_oned maps two-dimensional indices to a one-dimensional one 
// it takes in input:
// - the two indices row and col of a two dimensional data structure
// - the length of the row, rowlen
// it returns:
// - the corresponding one-dimensional index
int twod_to_oned(int row, int col, int rowlen){
    return row * rowlen + col;
}

// function mfind
// returns index of first occurence of integer n in vector v, -1 if not present
int mfind(int n, const std::vector<int>& v) {
    // For each number in the vector
    for (int i = 0; i < v.size(); i++) {
        // If this number is equal to the search target n, return the current index
        if (v[i] == n) {
            return i;
        }
    }
    // This line is only reached if the search target was not in the vector, so return -1 as required
    return -1;
}

// function check_sequence
// returns true if v contains all the numbers from 1 to v.size() and false otherwise
bool check_sequence(const std::vector<int>& v){
    // Create a vector to store the numbers 1 to n that need to be present
    std::vector<int> one_to_n;
    for (int i = 1; i < v.size() + 1; i++) {
        // Add the iterator to the vector, so it adds 1, 2, 3, 4, 5... to n
        one_to_n.push_back(i);
    }
    // For every number in the one_to_n vector
    // Which is the same as as saying for every number that needs to be present...
    for (int i = 0; i < v.size(); i++) {
        // ...Check if that number exists in the given vector
        if (mfind(one_to_n[i], v) == -1) {
            // If not, return false, because a single missing number is enough to nullify the check
            return false;
        }
    }
    // This line can only be reached if all numbers in the one_to_n vector were in vector v
    // So the check has passed, return true
    return true;
}

// function get_row
// takes in input:
// - a row index r
// - a one dimensional vector 'in' representing a sudoku
// provides in output:
// - a vector out containing the r-th row of in
// for example:
// r: 0; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 1 2 3 4
// r: 3; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 9 4 1 -7
// note that this function must (meaningfully) use function twod_to_oned
void get_row(int r, const std::vector<int>& in, std::vector<int>& out){
    // Calculate the row length, knowing that the vector represents a square matrix, its size can be square rooted
    int rowlen = std::sqrt(in.size());
    // Get the starting index of the row, as a 1D index
    int start_idx = twod_to_oned(r, 0, rowlen);
    // Iterate through the entire row, beginning with the above starting index, extending for one row length
    for (int i = start_idx; i < start_idx + rowlen; i++) {
        // Add the value of the current item to the output vector
        out.push_back(in[i]);
    }
}

// function get_col
// like get_row but for columns
// for example: 
// c: 0; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 1 4 4 9
// note that this function must (meaningfully) use function twod_to_oned
void get_col(int c, const std::vector<int>& in, std::vector<int>& out){
    // Calculate the row length, knowing that the vector represents a square matrix, its size can be square rooted
    int rowlen = std::sqrt(in.size());
    // Get the starting index of the column, as a 1D index
    int start_idx = twod_to_oned(0, c, rowlen);
    // Iterate through the entire column, beginning with the above starting index
    // Each iteration, a whole row needs to be jumped over, hence i += rowlen
    // All rows in the vector need to be covered over since any column extends to all rows, hence i < in.isze()
    for (int i = start_idx; i < in.size(); i += rowlen) {
        // Add the value of the current item to the output vector
        out.push_back(in[i]);
    }
}

// function get_subsq
// like the two functions above but for subsquares
// we consider subsquares to be indexed from left to right
// and then from top to bottom 
// for example:
/*
1 2 3 4
4 1 2 76
4 4 4 1
9 4 1 -7
*/
// subs: 0; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 1 2 4 1
// subs: 1; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 3 4 2 76
// subs: 2; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 4 4 9 4
// subs: 3; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 4 1 1 -7
// note that this function must (meaningfully) use function twod_to_oned
void get_subsq(int subs, const std::vector<int>& in, std::vector<int>& out){
    // Calculate the row length, knowing that the vector represents a square matrix, its size can be square rooted
    // Since the sudoku is a square, this is also the column length
    int rowlen = std::sqrt(in.size());
    // The length of a subdivision is the square root of the row length
    // This value (sublen) is the same as the number of subdivisions along a row, or along a column 
    int sublen = std::sqrt(rowlen);

    // The subsquare number (subs) can be used to calculate the 'coordinates' of a subsquare
    // The subsquares are numbered, so that (subs) is an index, identifying any unique subsquare
    // A row contains (sublen) subsquares, so the value of (subs) for any subsquare can tell us how many rows down that subsquare is
    // That makes it possible to get a row index, which is the number of complete rows above the subsquare in question times the number of rows in a subsquare
    // Which is calculated by (sublen) * (subs / sublen), since (sublen) is the number of rows a subsquare takes up, and the integer division (subs / sublen) gives the number of complete rows above a subsquare
    // To get a starting column, taking the modulo, so (subs % sublen), tells us how far down the row this subsquare is
    // So the starting column is the number of columns a subsquare takes up times the number of columns leading up to the subsquare
    // Which is (sublen) * (subs % sublen)
    int start_row = (sublen) * (subs / sublen);
    int start_col = (sublen) * (subs % sublen);
    // Iterate within the subsquare, from the starting row to the end of the subsquare
    for (int i = start_row; i < start_row + sublen; i++) {
        // Iterate within the subsqure, from the starting column to the end of the subsquare
        for (int j = start_col; j < start_col + sublen; j++) {
            // Add the value of the grid at this point to the out vector
            // This will iterate through all the columns in a row before moving to the next row
            // Giving the desired output order
            out.push_back(in[twod_to_oned(i, j, rowlen)]);
        }
    }
}

// function valid_sudoku 
// takes in input:
// - a one dimensional vector representing a sudoku
// returns:
// - a boolean which is true if the sudoku is valid and false if it isn't valid
bool valid_sudoku(const std::vector<int>& g){
    int side = std::sqrt(g.size()); 
    std::vector<int> seq;

    // for each row...
    for(int i = 0; i < side; i++){
        seq.clear();
        get_row(i, g, seq);

        if(!check_sequence(seq)){ 
            return false;
        }
    }

    // for each column...
    for(int i = 0; i < side; i++){
        seq.clear();
        get_col(i, g, seq);

        if(!check_sequence(seq)){ 
            return false;
        }
    }

    // for each subsquare...
   for(int i = 0; i < side; i++){
        seq.clear();
        get_subsq(i, g, seq);

        if(!check_sequence(seq)){ 
            return false;
        }
    }

    // if the program execution gets to here it means that 
    // it hasn't executed a "return false" above
    // so the sudoku is valid:
    return true;
}

int main(int argc, char* argv[]){
    if (argc != 2) {
        std::cout << "one argument needed" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<int> s;

    // beginning of block of code reading the sudoku from the text file
    std::ifstream infile;
    infile.open(argv[1]);

    if (!infile.is_open()) {
        std::cout << "error, can't open input file" << std::endl;
        return EXIT_FAILURE;
    }

    int tmp;
    while (infile >> tmp) {
        s.push_back(tmp);
    }
    // end of block of code reading the sudoku from the text file
    
    // we now have the content of the sudoku in vector s
    int side = std::sqrt(s.size());
    // assuming it is a valid square grid in terms of size
    // (if it isn't, the program will not work properly, which is expected)

    // printing the content of the sudoku (as a square);
    // the sudoku is stored as a one-dimensional vector
    // but the vector can be indexed using two indices
    // by converting the indices of a two dimensional representation
    // into the corresponding one-dimensional index (using our function twod_to_oned)

    for (int i = 0; i < side; i++) {
        for (int j = 0; j < side; j++) {
            std::cout << s[twod_to_oned(i, j, side)] << " ";
        }
        std::cout << std::endl;
    }

    // calling the function checking if the sudoku is a valid one:
    bool valid = valid_sudoku(s);

    if (valid) {
        std::cout << "valid" << std::endl;
    } else {
        std::cout << "not valid" << std::endl; 
    }

}