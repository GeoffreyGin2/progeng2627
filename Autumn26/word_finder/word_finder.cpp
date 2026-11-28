#include<vector>
#include<iostream>
#include<string>

bool find_word(const std::vector<std::string>&grid, std::string word, std::vector<std::string>& solution){
    bool found = 0;
    int rows = grid.size();
    int cols = grid[0].size();
    int len = word.size();

    //go through every row first
    int i = 0;
    while (!found && i < rows) {
        int j = 0;
        while (!found && j + len <= cols) {
            std::string s = grid[i].substr(j, len);
            if (s == word) {
                found = true;
                for (int k = 0; k < len; k++) {
                    solution[i][j + k] = word[k];
                }
            }
            j++;
        }
        i++;
    }

    //go through every column next

    int j = 0;
    while (!found && j < cols) {
        int i = 0;
        while (!found && i + len <= rows) {
            std::string s = "";
            for(int k = 0; k < len; k++){
                s+=grid[i+k][j];
            }
            if (s == word) {
                found = true;
                for (int k = 0; k < len; k++) {
                    solution[i+k][j] = word[k];
                }
            }
            i++;
        }
        j++;
    }

    return found;
}
void find_words(const std::vector<std::string>& grid, const std::vector<std::string>& words, std::vector<std::string>& solution, std::vector<std::string>& not_found){
    //initialize solutions grid to be #s
    int rows = grid.size();
    int cols = grid[0].size();
    for(int i = 0; i < rows; i++){
        solution.push_back(std::string(cols,'#'));
    }

    //for every word, search through the matrix to try find it + pass solution by reference
    for(int i = 0; i < words.size(); i++){
        bool found = find_word(grid,words[i],solution);
        if(!found){
            not_found.push_back(words[i]);
        }
    }
    
    
}


//main function used to test program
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
