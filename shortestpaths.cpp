#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip> 
using namespace std;

const long INF = -1;

char convert_hold(int hold)
{
    string test = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    return test[hold - 1]; 
}


int num_digits(long x) 
{
    if (x == 0)
    {
        return 1;
    }

    int count = 0;
    if (x < 0) 
    {
        x = -x;
        count++;
    }

    while (x > 0) 
    {
        x /= 10;
        count++;
    }
    return count;
}

void display_table(long matrix[26][26], int num_vertices, const string &label, bool use_letters = false) 
{
    cout << label << endl;

    long max_val = 0;
    for (int i = 0; i < num_vertices; i++) {
        for (int j = 0; j < num_vertices; j++) {
            long cell = matrix[i][j];
            if (cell != INF && cell > max_val) {
                max_val = cell;
            }
        }
    }

    int max_cell_width;
    if (use_letters) {
        max_cell_width = 1;    } else {
        long ref = max(static_cast<long>(num_vertices), max_val);
        max_cell_width = num_digits(ref);
    }

    cout << ' ';
    for (int j = 0; j < num_vertices; j++) {
        cout << setw(max_cell_width + 1) << static_cast<char>('A' + j);
    }
    cout << endl;

    for (int i = 0; i < num_vertices; i++) {
        cout << static_cast<char>('A' + i);
        for (int j = 0; j < num_vertices; j++) {
            cout << " " << setw(max_cell_width);
            if (matrix[i][j] == INF) {
                cout << "-";
            } else if (use_letters) {
                cout << static_cast<char>('A' + matrix[i][j]);
            } else {
                cout << matrix[i][j];
            }
        }
        cout << endl;
    }
    cout << endl;
}


void display_intermediate(char intermediate[26][26], int num_vertices, const string &label)
{
    cout << label << endl;

    cout << ' ';
    for (int j = 0; j < num_vertices; j++) {
        cout << " " << static_cast<char>('A' + j);
    }
    cout << endl;

    for (int i = 0; i < num_vertices; i++) {
        cout << static_cast<char>('A' + i);
        for (int j = 0; j < num_vertices; j++) {
            cout << " " << intermediate[i][j];
        }
        cout << endl;
    }
    cout << endl;
}


void floyd_warshall(long path[26][26], char intermediate[26][26], int num_vertices) 
{
    for (int k = 0; k < num_vertices; k++) {
        for (int i = 0; i < num_vertices; i++) {
            for (int j = 0; j < num_vertices; j++) 
            {
                if (path[i][k] == INF || path[k][j] == INF) 
                {
                    continue;
                }

                long new_dist = path[i][k] + path[k][j];

                if (path[i][j] == INF || new_dist < path[i][j]) {
                    path[i][j] = new_dist;
                    intermediate[i][j] = static_cast<char>('A' + k);
                }
            }
        }
    }
}

void print_path_steps(char intermediate[26][26], int start, int end)
{
    char mid = intermediate[start][end];

    if (mid == '-') 
    {
        cout << " -> " << static_cast<char>('A' +end);
        return;
    }
    int mid_index = mid - 'A';

    print_path_steps(intermediate, start, mid_index);

    print_path_steps(intermediate, mid_index, end);
}

void show_all_paths(long path[26][26], char intermediate[26][26], int num_vertices)
{
    for (int start = 0; start < num_vertices; start++)
    {
        for (int end = 0; end < num_vertices; end++)
        {
            char start_letter = static_cast<char>('A' + start);
            char end_letter   = static_cast<char>('A' + end);

            cout << start_letter << " -> " << end_letter << ", ";

            if (path[start][end] == INF)
            {
                cout << "distance: infinity, path: none" << endl;
            }
            else if (start == end)
            {
                cout << "distance: 0, path: " << start_letter << endl;
            }
            else
            {
                cout << "distance: " << path[start][end] << ", path: ";
                
                cout << start_letter;

                print_path_steps(intermediate, start, end);

                cout << endl;
            }
        }
    }
}

int main(int argc, const char *argv[]) 
{
    // Make sure the right number of command line arguments exist.
    if (argc != 2) 
    {
        cerr << "Usage: " << argv[0] << " <filename>" << endl;
        return 1;
    }

    // Create an ifstream object.
    ifstream input_file(argv[1]);

    // If it does not exist, print an error message.
    if (!input_file) 
    {
        cerr << "Error: Cannot open file '" << argv[1] << "'." << endl;
        return 1;
    }

    input_file.exceptions(ifstream::badbit);    
    string line;

    long dist[26][26];
    long path[26][26];
    char intermediate[26][26];
    int num_vertices = 0;
    char end_letter = 'A';

    try 
    {
        unsigned int line_number = 1;

        if (!getline(input_file, line))
        {
            cerr << "Error: Invalid number of vertices '' on line 1." << endl;
            return 1;
        }

        stringstream firstline(line);
        int check;

        if (!(firstline >> check) || check < 1 || check > 26)
        {
            cerr << "Error: Invalid number of vertices '" << line << "' on line 1." << endl;
            return 1;
        }

        num_vertices = check;
        end_letter = convert_hold(num_vertices);

        for (int i = 0; i < num_vertices; i++)
        {
            for (int j = 0; j < num_vertices; j++)
            {
                if (i == j) 
                {
                    dist[i][j] = 0;
                    path[i][j] = 0;
                } 
                else 
                {
                    dist[i][j] = INF;
                    path[i][j] = INF;
                }
                intermediate[i][j] = '-';
            }
        }

        line_number = 2;

        while (getline(input_file, line)) 
        {
            stringstream line_check(line);
            string input_1, input_2, input_3;

            if (!(line_check >> input_1 >> input_2 >> input_3))
            {
                cerr << "Error: Invalid edge data '" << line << "' on line " << line_number << "." << endl;
                return 1;
            }


            if (input_1.length() != 1 || input_1[0] < 'A' || input_1[0] > end_letter)
            {
                cerr << "Error: Starting vertex '" << input_1 << "' on line " <<  line_number << " is not among valid values A-" << end_letter << "." << endl;
                return 1;
            }

            if (input_2.length() != 1 || input_2[0] < 'A' || input_2[0] > end_letter)
            {
                cerr << "Error: Ending vertex '" << input_2 << "' on line " <<  line_number << " is not among valid values A-" << end_letter << "." << endl;
                return 1;
            }

            long convert_input_3;
            {
                string input_3_str = input_3;
                stringstream back_end_int(input_3_str);
                char lefendver_w;

                if (!(back_end_int >> convert_input_3) || (back_end_int >> lefendver_w) || convert_input_3 <= 0)
                {
                    cerr << "Error: Invalid edge weight '" << input_3_str << "' on line " << line_number << "." << endl;
                    return 1;
                }
            }

            int u = input_1[0] - 'A';
            int v = input_2[0] - 'A';

            dist[u][v] = convert_input_3;
            path[u][v] = convert_input_3;

            ++line_number;
        }

        input_file.close();
    }
    catch (const ifstream::failure &f) 
    {
        cerr << "Error: An I/O error occurred reading '" << argv[1] << "'." << endl;
        return 1;
    }

    display_table(dist, num_vertices, "Distance matrix:");

    floyd_warshall(path, intermediate, num_vertices);

    display_table(path, num_vertices, "Path lengths:");

    display_intermediate(intermediate, num_vertices, "Intermediate vertices:");

    show_all_paths(path, intermediate, num_vertices);

    return 0;
}
