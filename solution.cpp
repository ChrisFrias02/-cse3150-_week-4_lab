#include <iostream>
#include <vector>
#include <stack>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <iterator>  
#include <random> 

using namespace std;

void write_board_csv(const vector<vector<int>>& board, bool first) {
    ios_base::openmode mode = ios::app;
    if (first) mode = ios::trunc;
    ofstream fout("game_output.csv", mode);
    if (!fout) return;
    for (int r=0;r<4;r++){
        for (int c=0;c<4;c++){
            fout<<board[r][c];
            if (!(r==3 && c==3)) fout<<",";
        }
    }
    fout<<"\n";
}

void print_board(const vector<vector<int>>& board, bool first) {
    // TODO: implement print_board here
    cout << "\nBoard:\n";
    for (const auto& row : board) {
        for (int v : row) cout << v << "\t";
        cout << "\n";
    }
    cout << "\n";
    write_board_csv(board, first);
}

// TODO: use algorithms to spawn properly
void spawn_tile(vector<vector<int>>& board) {
    // collect empty cells
    vector<pair<int,int>> empty;
    for (int r=0;r<4;r++)
        for (int c=0;c<4;c++)
            if (board[r][c]==0) empty.emplace_back(r,c);

    if (empty.empty()) return;

    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> pos_dist(0, (int)empty.size()-1);
    std::uniform_int_distribution<int> ten(1,10);

    auto [r,c] = empty[pos_dist(rng)];
    board[r][c] = (ten(rng) <= 9) ? 2 : 4;
}

// TODO: Compress a row, remove zeroes, and then pad with zeroes at the end
std::vector<int> compress_row(const std::vector<int>& row) {
    std::vector<int> out;
    out.reserve(4);
    std::copy_if(row.begin(), row.end(), std::back_inserter(out),
                 [](int x){return x!=0;});
    while(out.size()<4) out.push_back(0);
    return out;
}
// TODO: Merge a row (assumes the row is already compressed)
std::vector<int> merge_row(std::vector<int> row) {
    for(int i=0;i<3;i++){
        if(row[i]!=0 && row[i]==row[i+1]){
            row[i]*=2; row[i+1]=0; i++;
        }
    }
    return compress_row(row);
}

// TODO: use copy_if and iterators
bool move_left(vector<vector<int>>& board){
    bool changed=false;
    for(int r=0;r<4;r++){
        auto before=board[r];
        auto after=merge_row(compress_row(before));
        if(after!=before) changed=true;
        board[r]=after;
    }
    return changed;
}

// TODO: use reverse iterators
bool move_right(vector<vector<int>>& board){
    bool changed=false;
    for(int r=0;r<4;r++){
        auto before=board[r];
        reverse(board[r].begin(), board[r].end());
        auto after=merge_row(compress_row(board[r]));
        reverse(after.begin(), after.end());
        if(after!=before) changed=true;
        board[r]=after;
    }
    return changed;
}

// TODO: use column traversal
bool move_up(vector<vector<int>>& board){
    bool changed=false;
    for(int c=0;c<4;c++){
        vector<int> col;
        for(int r=0;r<4;r++) col.push_back(board[r][c]);
        auto before=col;
        auto after=merge_row(compress_row(col));
        if(after!=before) changed=true;
        for(int r=0;r<4;r++) board[r][c]=after[r];
    }
    return changed;
}

// TODO: use column traversal with reverse
bool move_down(vector<vector<int>>& board){
    bool changed=false;
    for(int c=0;c<4;c++){
        vector<int> col;
        for(int r=0;r<4;r++) col.push_back(board[r][c]);
        auto before=col;
        reverse(col.begin(), col.end());
        col=merge_row(compress_row(col));
        reverse(col.begin(), col.end());
        if(col!=before) changed=true;
        for(int r=0;r<4;r++) board[r][c]=col[r];
    }
    return changed;
}


int main(){
    srand(time(nullptr));
    vector<vector<int>> board(4, vector<int>(4,0));
    spawn_tile(board);
    spawn_tile(board);

    stack<vector<vector<int>>> history;
    bool first=true;

    while(true){
        print_board(board, first);
        first=false;
        cout<<"Move (w=up, a=left, s=down, d=right), u=undo, q=quit: ";
        char cmd;
        if (!(cin>>cmd)) break;
        if (cmd=='q') break;

        if (cmd=='u') {
            // TODO: get the history and print the board and continue
            if(!history.empty()){board=history.top();history.pop();}
            continue;
        }

        vector<vector<int>> prev = board;
        bool moved=false;
        if (cmd=='a') moved=move_left(board);
        else if (cmd=='d') moved=move_right(board);
        else if (cmd=='w') moved=move_up(board);
        else if (cmd=='s') moved=move_down(board);

        if (moved) {
            // TODO: Store the previous state here!
            history.push(prev);
            spawn_tile(board);
        }
    }
    return 0;
}
