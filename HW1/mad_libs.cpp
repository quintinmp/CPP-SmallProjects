#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;
// QUINTIN PAVILONIS
// NET ID: quinpav

string program_name;
// No Changes needed, this method queries a user for input
/**
 * GetMadLibFile
 * @param input_file, This is a filestream that will open the user's file and be
 * available to main to access the file outside of the method
 * @returns A boolean, True if the file opened without error. False if the file
 * failed to open or the "exit" command was used
 */
bool GetMadLibFile(ifstream& input_file) {
  if (input_file.is_open()) input_file.close();
  cout << "Please enter a valid Mad Libs File or 'exit' to close: ";
  string filename;
  getline(cin, filename);
  string temp = filename;
  transform(filename.begin(), filename.end(), filename.begin(),
            [](unsigned char c) { return tolower(c); });
  if (filename == "exit") {
    cout << "Exiting program, Thanks for playing!\n";
    return false;
  }
  input_file.open(temp, ifstream::in);
  if (!input_file) {
    cerr << program_name
         << ", Function: GetMadLibFile. Error File cannot be found/opened: "
         << filename << ".\n";
    return false;
  }
  return true;
}

/**
 * IsFillInBlank
 * @param word, This is a reference to a string that will be checked to
 * see if the first and last characters are _ (underscore)
 * @returns A boolean, True if the string begins and ends with _ (underscore) to check for blank strings,
 * returns false if otherwise
 */
bool IsFillInBlank(const string& word) {
  return (word[0] == '_') && (word[word.length() -1] == '_');
}

/**
 * GetUserResponse
 * @param fill_in, This is a string taken in from input file and used here to 1. remove any underscores and build
 * new string, and 2. display input prompt to take in user input, add quotation marks to beginning and end
 * @returns A string, this is the user input string
 */
string GetUserResponse(string& fill_in) {
  string out;
  string user_input;
  size_t out_start = fill_in.find('_') + 1;
  size_t out_end = fill_in.rfind('_');
  // build new out string by placing any characters that are not underscore into new string
  if (out_start != string::npos && out_end != string::npos && out_start < out_end) {
    out = fill_in.substr(out_start, out_end - out_start);
  }
  // take in user input and place quotation around string built from loop above
  //Code fragment from HW1 page
  cout << "Please enter a \"" << out << "\": ";
  //Code fragment ends here
  getline(cin, user_input);
  return user_input;
}


int main(int, char* argv[]) {
  program_name = argv[0];
  // Create the File reading ifstream.
  ifstream input_file;
  while (GetMadLibFile(input_file)) {
    string line;    // A string to save each line of the input file to
    string output;  // A string to save your in progress mad lib file

    while (!input_file.eof()){
      if(getline(input_file, line)) {
      istringstream iss(line);
      string word;
      string user_response;
      string line_output;

      while (iss >> word) {
        if(IsFillInBlank(word)) {
          user_response = GetUserResponse(word);
          line_output += user_response + " ";
        } else {
          line_output += word + " ";
        }
      }
      output += line_output + "\n";
      }
    }
    if(!output.empty()) {
        cout << "Your MadLib!\n\n" << output << endl;
      }
    input_file.close();
  }
  return 0;
}
