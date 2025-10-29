#include <iostream> //Allows program to output data to screen
#include <string>
#include <vector>
#include <iomanip> //To use setw() for alligning the column width on matricies
#include <fstream> //Allows program to read and/or write files
using namespace std; //Eliminates need to repeat std:: for cout, cin, and endl

vector<int> form_row(const string &str) {
    vector<int> array;
    string temp = "";
    for (int i = 0; i < str.size(); i++) {
        char c = str[i];
        if (c != ' ') {
            temp += c;
        } else {
            array.push_back(stoi(temp));
            temp = "";
        }
    }
    if (!temp.empty()) array.push_back(stoi(temp)); //Makes sure last number is added to row
    return array;
}

void print_matrix(vector<vector<int> > &matrix) {
    for (int i = 0; i < matrix.size(); i++) {
        for (int j = 0; j < matrix[i].size(); j++) {
            cout << setw(4) << matrix[i][j]; //right-alligned matrix 
        }
        cout << endl;
    }
}

void load_matrix_data(vector<vector<int> > &matrix_one, vector<vector<int> > &matrix_two, int &N) {
    int i = 0; //For tracking the index of the current line when opening the file
    string line, f_name; //Variable for each line of the file and file name
    cout << "Enter Matrix file: "; //Prompts user for file name
    cin >> f_name; //User input enters file name into f_name
    ifstream file (f_name); //opens the file
    if (file.is_open()) { //If the file is open:
        while (getline(file,line)) { //Reading from file performed with getline
            if (line.empty()) continue; //skips blank lines in file
            if (i == 0) {
                N = stoi(line);
                matrix_one.assign(N, vector<int>(N));
                matrix_two.assign(N, vector<int>(N));
            } else if (i <= N) {
                vector<int> row = form_row(line);
                matrix_one[i-1] = row;
            } else if (i > N && i <= N*2) {
                vector<int> row = form_row(line);
                matrix_two[i-N-1] = row;
            }
            i++; //Increment the index
        }
        file.close(); //Close file when finished
    }
    else cout << "Unable to open file"; //File could not be opened

    //Print the matricies with proper formatting:
    cout << "Matrix One: \n";
    print_matrix(matrix_one);
    cout << "Matrix Two: \n";
    print_matrix(matrix_two);
}

void add_matricies(vector<vector<int> > &matrix_one, vector<vector<int> > &matrix_two, int &N) {
    vector<vector<int> > matrix_sum; //Variable to store the sum of both matricies
    matrix_sum.assign(N, vector<int>(N)); //Set matrix dimensions accordingly
    //For each row in matrix one:
    for (int i = 0; i < matrix_one.size(); i++) {
        vector<int> row; //Variable to store the local row
        //For each value in each row:
        for (int j = 0; j < matrix_one[i].size(); j++) {
            //Add each element
            int sum = matrix_one[i][j] + matrix_two[i][j];
            row.push_back(sum);
        }
        matrix_sum[i] = row;
    }
    cout << "Matrix Sum: \n";
    print_matrix(matrix_sum);
}

void multiply_matricies(vector<vector<int> > &matrix_first, vector<vector<int> > &matrix_second, int N) {
    int col_num = N, row_num = N; //For tracking the current column and row number in the process
    vector<vector<int> > matrix_product;
    matrix_product.assign(N, vector<int>(N));
    //For each row in first matrix
    for (int i = 0; i < N; i++) {
        //For each column in second matrix
        for (int j = 0; j < N; j++) {
            //For each element in the row/column
            for (int k = 0; k < N; k++) {
                matrix_product[i][j] += matrix_first[i][k] * matrix_second[k][j];
            }
        }
    }
    cout << "Matrix Multiplication: \n";
    print_matrix(matrix_product);
}

int main() {
    int N; //Size of the N value of matrix NxN will be stored here
    vector<vector<int> > matrix_one, matrix_two; //Vector variable for both matricies
    load_matrix_data(matrix_one, matrix_two, N); //Loads the matrix data (lab problem 1)
    add_matricies(matrix_one, matrix_two, N); //Function adds two matricies and displays result (lab problem 2)
    multiply_matricies(matrix_one, matrix_two, N); //Multiplies two matricies and displays dot product (lab problem 3)
    return 0; //Execute main successfully
}

