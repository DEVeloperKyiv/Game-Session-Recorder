#include <iostream>
#include <fstream> // file handling
#include <filesystem> // for folders
#include <conio.h> // console input/output
#include <string>
#include <vector>
#include <algorithm>

// SESSION DATA STORAGE FORMAT (in a text file)
// [session_id], [game_name], [players]
// [players] = [p1], [p2], [p3] ... [pn]

using std::cin;
using std::cout;
using std::string;
using std::vector;
using std::endl;

struct Session {
    int m_id;
    string m_game_name;
    vector<string> m_players; //later change to player IDs
    int m_player_count;
};

struct Game
{
    string m_name;
    int m_playcount;
};

vector<Session> sessions;
int game_count = 0;
int session_count_f = 0;

void add_session_v(string name_game) { // add session to VECTOR
    sessions.push_back({ game_count, name_game });
    string player;
    cout << "input player name, or input - to stop\n";
    cin >> player;

    while (player != "-") {
        sessions.back().m_players.push_back(player);
        cin >> player;
    }
    game_count++;
}

void add_session_f(){ // add session to FILE

    std::fstream session_file("sessions.txt", std::ios::app);
    if (session_file.is_open()) {
        //cout << "\nfile open for writing\n";//DEBUG

        string name_game, player, new_line;
        int player_count = 0;

        cout << "enter name of the game: ";
        cin >> name_game;
        sessions.push_back({ game_count, name_game });

        new_line = std::to_string(session_count_f) + "," + name_game + ","; // string to be written to the file

        cout << "input player name, or input - to stop\n";    //DEBUG
        cin >> player;

        while (player != "-") {
            new_line += player + " "; // add player names
            sessions[game_count].m_players.push_back(player);
            cin >> player;
        }

        //new_line = new_line.substr(0, new_line.size() - 1); // remove extra space at the end <-- DON'T DO THAT EVERYTHING BREAKS
                                                              // print_session() depends on it
        session_file << new_line << "\n";
        session_count_f++;
        
        //cout << "\nwriteline = " << new_line << "\n";       //DEBUG
        session_file.close();
    } 
    else cout << "add_session_f() failed to open file\n";
}

int extract_session_id(string line) {   // assume line format is: [session_id], [game_name], [players_v]
    //cout << "id = " << line.substr(0, line.find(','));
    return std::stoi(line.substr(0, line.find(',')));
}
string extract_game_name(string line) { // assume line format is: [session_id],[game_name],[players_v]
    string temp_line = line.substr(line.find(',') + 1);
    //cout << " g name = " << temp_line.substr(0, temp_line.find(','));
    return temp_line.substr(0, temp_line.find(','));
}
vector<string> extract_players(string line) {
    vector<string> players_v;

    line = line.substr(line.find(',') + 1, line.size()); // remove id from left
    //cout << " reading = " << line;

    line = line.substr(line.find(',') + 1, line.size()); // remove game_name from left
    //cout << " reading = " << line;                                //DEBUG

    string player_name;
    int delim;
    while (line.size() > 0) {
        //cout << "line = "<<line<<" size = "<<line.size() << "\n"; //DEBUG
        delim = line.find(' ');
        player_name = line.substr(0, delim);
        line = line.substr(delim + 1, line.size());
        players_v.push_back(player_name);
    }
    return players_v;
}

void file_to_vector() {
    string temp_line, line, game_name;
    vector<string> players_v;
    int id, delim;

    sessions.clear(); // empties the vector

    std::fstream session_file("sessions.txt", std::ios::in);
    if (session_file.is_open()) {
        int new_game_count = 0;
        while (std::getline(session_file, line)) {
            //cout << "reading1"; //DEBUG
            id = extract_session_id(line);
            //cout << "reading2"; //DEBUG
            game_name = extract_game_name(line);
            //cout << "reading3"; //DEBUG
            players_v = extract_players(line);
            //cout << "reading4"; //DEBUG
            int player_count = players_v.size();
            sessions.push_back({ id, game_name, players_v, player_count });

            new_game_count++;
        }
        game_count = new_game_count;
        //cout << "file converted"; //DEBUG
    }
    else {
        cout << "error f_to_v file opening\n";
    }
}

void view_session_v(int id) { // view session from VECTOR
    
    if (id <= game_count - 1 and id >= 0) {
        Session x = sessions[id];
        string players_s = "";
        for (int i = 0; i < x.m_players.size(); i++) {
            players_s += x.m_players[i] + ", ";
        }
        players_s = players_s.substr(0, players_s.size() - 2);
        cout <<   "| ID: " <<x.m_id 
              << " | Game: " << x.m_game_name 
              << " | Players: " << players_s << " |\n";
    }
    else cout << "such id does not exist\n";
}

void print_session(string line) {
    string temp_line;
    string session_id = line.substr(0, line.find(','));
    temp_line = line.substr(line.find(',') + 2, line.size()); // remove session_id from temp_line
    //cout << "new_line = '" << new_line << "'\n"; //DEBUG
    string game_name = temp_line.substr(0, temp_line.find(','));
    temp_line = temp_line.substr(temp_line.find(',') + 2, temp_line.size()); // remove game_name from temp_line
    
    vector<string> players_v;
    string player_name;
    int i;
    do { // fill vector players_v with player_name strings
        i = temp_line.find(' ');
        player_name = temp_line.substr(0, i);
        //cout << "playername = "<<player_name<<"'" << "\n"; //DEBUG
        players_v.push_back(player_name);
        temp_line = temp_line.substr(i + 1, line.size()); // remove leftmost player_name from temp_line
        //cout << "templine = "<<temp_line << "\n"; //DEBUG
    } while (temp_line.size() > 0);

    string players_s = "";

    for (i = 0; i < players_v.size(); i++) {
        players_s += players_v[i] + ", "; // constructing string of player names
    }
    cout << "\n| Session ID: " << session_id 
         <<  " | Game: " << game_name 
         <<  " | Players: " << players_s.substr(0, players_s.size() - 2) << " |\n";
       //<<  " | Date: " << session_date

}
void view_session_f(int id) {
    std::fstream session_file("sessions.txt", std::ios::in);
    if (session_file.is_open()) {
        string line; // storing lines of session_file
        int current_id{};

        try {
            do {
                //if (current_id == id) cout << "why are you still running"; //DEBUG
                std::getline(session_file, line);
                current_id = std::stoi(line.substr(0, line.find(','))); // extract session_id
                //cout << "current line = " << current_id << " '" << line << "'" << "\n"; //DEBUG
                //if (current_id == id) cout << "exit now PLEASE\n"; //DEBUG
            } while (current_id != id);

            //cout << "final = " << current_id << "\n"; //DEBUG
            print_session(line);
            //cout << "printed"; //DEBUG
        }
        catch (...) {
            cout << "Error reading lines; id out of range";
        }
        session_file.close();
    }
    else cout << "\nview_session_f() failed to open file\n";
}
void count_sessions() { // updates session_count_f

    std::fstream session_file("sessions.txt", std::ios::in);

    if (session_file.is_open()) {
        string line; // storing lines of session_file
        session_count_f = 0;

        while (std::getline(session_file, line)) {
            session_count_f++; // counting lines(sessions) to determine session_id
            //cout << "sessions = " << session_count_f << "\n";//DEBUG
        }
        session_file.close();
    }
    else {
        cout << "\ncount_sessions failed to open file\n";
    }
}
void view_sessions_by_name(string game_name) {
    for (int i = 0; i < sessions.size(); i++) {
        if (sessions[i].m_game_name == game_name) {
            view_session_v(i);
        }
    }
}
void view_all() {
    for (int i = 0; i < game_count; i++) {
        view_session_v(i);
    }
}

int view_player_stats(string player_name) {
    int total_played = 0;
    vector<int> sessions_played;
    vector<Game> games_played;

    for (int i = 0; i < game_count; i++) {
        if (std::find(sessions[i].m_players.begin(), sessions[i].m_players.end(), player_name) != sessions[i].m_players.end()) {
            total_played++;
            
            sessions_played.push_back(sessions[i].m_id);
            
            bool already_played = false;
            int x;
            for (int j = 0; j < games_played.size(); j++) {
                if (sessions[i].m_game_name == games_played[j].m_name) already_played = true;
                x = j;
                break; // break use detected, social credit decreased
            }

            if (already_played) games_played[x].m_playcount++;
            else games_played.push_back({ sessions[i].m_game_name, 1 });
        }
    }

    if (total_played == 0) {
        cout << "No player found with name '" << player_name << "'\n";
        return -1;
    }
    cout << "\n| Total sessions played = " << total_played << " | ";
    cout << "ID's of sessions played by " << player_name << ": ";
    for (int i = 0; i < sessions_played.size(); i++) {
        cout << sessions_played[i] << " ";
    }
    cout << "|\n";
    for (int i = 0; i < games_played.size(); i++) {
        cout << "| " << games_played[i].m_name << " = " << games_played[i].m_playcount << endl;
    }
    return 0;
}

bool compare_game_names(Session s1, Session s2) {
    return s1.m_game_name < s2.m_game_name;
}
bool compare_session_id(Session s1, Session s2) {
    return s1.m_id < s2.m_id;
}
bool compare_player_count(Session s1, Session s2) {
    return s1.m_players.size() > s2.m_players.size();
}

void prompt() {
    cout
        << "\nPress a - add a new session\n"
        << "Press v - view a session\n"
        << "Press g - view sessions by game name\n"
        << "Press l - view all sessions\n"
        << "Press p - view player statistics\n"
        << "Press q - quit program\n";
}

int main()
{
    std::fstream session_file("sessions.txt", std::ios::in);

    if (!session_file.is_open()) {
        std::fstream new_file("sessions.txt", std::ios::out);
        new_file.close();
        cout << "\nnew file created\n";
    }
    else session_file.close();

    char key;

    cout << "Game Session Recorder now running\n";

    count_sessions();
    file_to_vector();

    // main loop
    prompt();
    while ((key = _getch()) != 'q') {
        // add new session
        if (key == 'a') {
            add_session_f();
            file_to_vector();
        }
        // view a session by its id
        if (key == 'v') {
            string id;
            cout << "\ninput session ID to view: ";
            cin >> id;
            bool isValid = true;
            for (char c : id) {
                if (!isdigit(c)) {
                    cout << "non digit ID entered\n";
                    isValid = false;
                }
            }
            if (isValid) {
                cout << endl;
                view_session_v(stoi(id));
            }
        }
        if (key == 'g') {
            string game_name;
            cout << "\ninput game name to view: ";
            cin >> game_name;
            cout << endl;
            view_sessions_by_name(game_name);
        }
        if (key == 'p') {
            string player_name;
            cout << "\ninput player name: ";
            cin >> player_name;
            view_player_stats(player_name);
        }

        if (key == 'l') {
            cout << "\nViewing all sessions now:\n"
                 << "Press n - sort sessions by game name\n"
                 << "Press i - sort sessions by ID\n"
                 << "Press p - sort sessions by player count\n\n";
            key = _getch();
            if (key == 'n') {
                std::sort(sessions.begin(), sessions.end(), compare_game_names);
                view_all();
            }
            else if (key == 'i') {
                std::sort(sessions.begin(), sessions.end(), compare_session_id);
                view_all();
            }
            else if (key == 'p') {
                std::sort(sessions.begin(), sessions.end(), compare_player_count);
                view_all();
            }
        }
        prompt();
    }
    cout << "\nprogram session ended\n";
}