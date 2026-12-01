#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <fstream>

// Return start index if the word was in the string, and -1 if not present
int check_word_in_str(std::string in, std::string word) {
    // The number of characters that have matched between the word and a portion of string so far
    // This is also the index of the next character to compare for in the word
    // Because if 1 character matches between the word and a section of the string,
    // Then word[1] needs to be matched to the next character in the string
    int char_count = 0;
    for (int i = 0; i < in.size(); i++) {
        // If there is a match between the current char in string, and the next expected match character for the word
        if (in[i] == word[char_count]) {
            // Add 1 onto char_count, so that in the next iteration we move on to the next character in word and compare the string with that
            char_count += 1;
        } else {
            // If no match, reset our progress, set char_count to 0 so that we start looking from the beginning of (word)
            char_count = 0;
        }
        // ! This below statement was originally the first executed thing in the loop, which caused an error
        // ! Where if the word to be found was present and ended at the last index, a match would not be passed on
        // Checking for a match after the above logic prevents the oversight
        if (char_count == word.size()) {
            // Return the index where the found word starts at
            return i - word.size() + 1;
        }
    }
    // At this point, no math was found across the entire string, so return -1
    return -1;
}

// Whenever a word is found within a row, draw it onto the solution, which is an empty grid of #'s
void draw_row(std::vector<std::string>& solution, std::string word, int row_idx, int within_row_idx) {
    // Since drawing a word along a single row only needs an iteration within one row,
    // Take i from the start point in that row (which is where the word to be drawn is)
    // And go up to the word's length
    for (int i = within_row_idx; i < within_row_idx + word.size(); i++) {
        // Set each character within the desired section of solution[row_idx] to a character in word
        // The entire word is drawn, starting from index 0 up to the word's size
        // Which can be done easily by taking word[i - within_row_idx]
        solution[row_idx][i] = word[i - within_row_idx];
    }
}

// Whenever a word is found within a column, draw it onto the solution, which is an empty grid of #'s
void draw_col(std::vector<std::string>& solution, std::string word, int col_idx, int within_col_idx) {
    // Since drawing a word along a single column only needs an iteration within one column,
    // Take i from the start point in that column (which is where the word to be drawn is)
    // And go up to the word's length
    for (int i = within_col_idx; i < within_col_idx + word.size(); i++) {
        // The entire word is drawn, starting from index 0 up to the word's size
        // Which can be done easily by taking word[i - within_col_idx]
        solution[i][col_idx] = word[i - within_col_idx];
    }
}

// Take a column in the grid and convert it into a string
std::string column_to_string(const std::vector<std::string>& grid, int column) {
    // Set the output string to an empty one
    std::string output = "";
    // For each row in the grid, take the character in the specified column, and add it to the output
    for (int i = 0; i < grid.size(); i++) {
        output.push_back(grid[i][column]);
    }
    // Return this output
    return output;
}

void find_words (
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
) {
    // Set the solution grid to be empty
    solution = {};
    // Use the (hashes) string to store the amount of hashes per each row in solution
    std::string hashes = "";
    // Fill the (hashes) string with the right number of hashes
    for (int i = 0; i < grid[0].size(); i++) {
        hashes += "#";
    }
    // For each row in the grid, add a row of hases into the solution grid
    for (int i = 0; i < grid.size(); i++) {
        solution.push_back(hashes);
    }

    // The value (wcheck) is used to help draw the word
    // Since the word can be within a row, we need to know its position in the row to draw it accurately
    // Same thing for the case of a word in a column
    // (wcheck) also acts as a gauge for if the word was found, -1 if not found
    int wcheck = -1;
    // The value of (found) represents if the word was found within the entire grid
    // (wcheck) ony represents if the word was found within a single row or column, hence (found) is its own variable
    bool found;
    // For all the words that need to be found
    for (int word = 0; word < words.size(); word++) {
        // Assume the word is not found, only change this assumption if the word is found
        found = false;
        // Go through all rows in the grid to find the word
        for (int row = 0; row < grid.size(); row++) {
            // Scan a single row for the word
            wcheck = check_word_in_str(grid[row], words[word]);
            // If the word was found, set (found) to true, and draw this word into the solution
            if (wcheck != -1) {
                found = true;
                draw_row(solution, words[word], row, wcheck);
            }
        }
        // Go through all rows in the grid to find the word
        for (int col = 0; col < grid[0].size(); col++) {
            // Scan a single column for the word, using the function column_to_string to turn the column
            // into a string, readable by the scanning function check_word_in_str
            wcheck = check_word_in_str(column_to_string(grid, col), words[word]);
            // If the word was found, set (found) to true, and draw this word into the solution
            if (wcheck != -1) {
                found = true;
                draw_col(solution, words[word], col, wcheck);
            }
        }
        // If the word wasn't found, add it to the list of words that were not found
        if (!found) {
            not_found.push_back(words[word]);
        }
    }

    // This was a part of my initial planning to write this code, roughly outlining the main for loop
    // For each word:
        // Take the rows, and turn columns into nice strings, to go into a unidirectional checker
        // Make 2 streams, one for row operation, one for column operation
        // If checker found a word, draw it on the expected solution
        // If checker fails for entire grid, add the word to not found list
}


// A single test case in here, nicely printed out
int main(){
    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}