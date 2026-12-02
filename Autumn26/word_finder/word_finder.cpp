#include <iostream>
#include <string>
#include <vector>

void generate_blank_grid(const std::vector<std::string>& grid, std::vector<std::string>& solution) {
    int row_length = grid[0].size();
    int col_length = grid.size();

    std::string single_row;
    for (int i = 0; i < row_length; i++) single_row.push_back('#');
    for (int i = 0; i < col_length; i++) solution.push_back(single_row);
}

int find_word_in_string(const std::string& word, const std::string& input) {
    //set mathching index 0
    int matching_index = 0;
    //iterate through string, increment matching index if matches, if until = word_length early return starting index
    for (int i = 0; i<input.size(); i++) {
        if (input[i]==word[matching_index]) matching_index++;
        else matching_index = 0;

        if (matching_index==word.size()) return i - matching_index + 1;
    }
    //else return -1
    return -1;
}

std::string extract_column(const int index, const std::vector<std::string>& grid) {
    //create output string
    std::string output;
    //iterate over rows and extract index as to ouput string
    for (int i = 0; i<grid.size(); i++) {
        output.push_back(grid[i][index]);
    }
    //return output
    return output;
}

void find_single_word(
    const std::vector<std::string>& grid, 
    const std::string& word,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
) {
    //set flag to -1
    int found_index = -1;

    //run find word in string on all rows
    for (int i = 0; i<grid.size(); i++) {
        found_index = find_word_in_string(word, grid[i]);

        if (found_index!=-1) {
            //display solution
            for (int j = 0; j<word.size(); j++) solution[i][j+found_index] = word[j];

            //eary return if found
            return;
        }
    }


    // if flag not hit, do it again with columns
    for (int i = 0; i<grid[0].size(); i++) {
        found_index = find_word_in_string(word, extract_column(i, grid));

        if (found_index!=-1) {
            //display solution
            for (int j = 0; j<word.size(); j++) solution[j+found_index][i] = word[j];

            //eary return if found
            return;
        }
    }

    // if not hit, add to not_found
    if (found_index==-1) not_found.push_back(word);
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
) {
    //generate blank grid
    generate_blank_grid(grid, solution);

    //run find single word on all words
    for (int i = 0; i<words.size(); i++) find_single_word(grid, words[i], solution, not_found);
}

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