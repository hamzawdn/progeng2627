#include "word_finder.cpp"

// Test for function column_to_string
/*
TEST FOR FUNCTION column_to_string
OUTPUT IS AS EXPECTED, ALL COLUMNS ARE CORRECT
int main() {
    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };
    std::cout << "Output: " << std::endl;
    for (int i = 0; i < grid[0].size(); i++) {
     std::cout << column_to_string(grid, i) << std::endl;
    }
}
*/

// Test for whole program
/*
// FIRST TEST PASSED
int main() {
    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };
    std::cout << "Output: " << std::endl;
    for (int i = 0; i < grid[0].size(); i++) {
     std::cout << column_to_string(grid, i) << std::endl;
    }
}
// SECOND TEST INITIALLY FAILED
// Within the iterators over all rows and columns, I copied over the upper limit grid.size() from the row iterator to the column iterator, though it needed to be grid[0].size() for columns
// AFTER FIXING, THE TEST PASSED
int main(){
    std::vector<std::string> grid = {
        "xappleboopg",
        "dzeaskbxzkg",
        "swakozkzbcc",
        "bxnqorcgooy",
        "uyuettpktab",
        "tythtyeifng"
    };
    std::vector<std::string> words = {"peanut", "bot", "swak", "apple", "boop"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }
}
*/