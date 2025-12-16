#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

//
// Function: getTeams
// Preconditions: filename exists
// Postconditions: returns vector of team names; throws/returns empty on failure
//
std::vector<std::string> getTeams(const std::string& filename) {
    std::ifstream in(filename);
    std::vector<std::string> teams;
    if (!in) return teams;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty()) teams.push_back(line);
    }
    return teams;
}

std::vector<std::string> getWinners(const std::string& filename) {
    std::ifstream in(filename);
    std::vector<std::string> winners;
    if (!in) return winners;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty()) winners.push_back(line);
    }
    return winners;
}

//
// Function: findWinnerCount
// Preconditions: winners contains winner names
// Postconditions: returns the number of times 'team' appears
//
int findWinnerCount(const std::vector<std::string>& winners, const std::string& team) {
    return static_cast<int>(std::count(winners.begin(), winners.end(), team));
}

//
// Function: toLower
// Helper for case-insensitive comparison
//
std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::tolower(c); });
    return s;
}

//
// Function: normalizeTeam
// Match user input to canonical team name using case-insensitive search
//
bool normalizeTeam(const std::vector<std::string>& teams, const std::string& input, std::string& matched) {
    std::string needle = toLower(input);
    for (const auto& t : teams) {
        if (toLower(t) == needle) { matched = t; return true; }
    }
    return false;
}

void promptTeamLoop(const std::vector<std::string>& teams, const std::vector<std::string>& winners) {
    std::cout << "Enter a team name to see total World Series wins.\n";
    std::cout << "(Type DONE to exit)\n";
    while (true) {
        std::cout << "> ";
        std::string input;
        std::getline(std::cin, input);
        if (toLower(input) == "done") break;
        if (input.empty()) { std::cout << "Please enter a team name.\n"; continue; }

        std::string canonical;
        if (!normalizeTeam(teams, input, canonical)) {
            std::cout << "Team not found. Try again (check spelling from Teams.txt).\n";
            continue;
        }
        int wins = findWinnerCount(winners, canonical);
        std::cout << canonical << " have won " << wins << " World Series.\n";
    }
}

int main() {
    const std::string teamsFile = "Teams.txt";
    const std::string winnersFile = "WorldSeriesWinners.txt";

    auto teams = getTeams(teamsFile);
    auto winners = getWinners(winnersFile);

    if (teams.empty() || winners.empty()) {
        std::cerr << "Error: Ensure Teams.txt and WorldSeriesWinners.txt are in the working directory.\n";
        return 1;
    }

    promptTeamLoop(teams, winners);
    return 0;
}
