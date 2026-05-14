#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct Team {
    int id;
    string name;
    string sport;
    int wins;
    int losses;
    int points;
};

int insertionSteps = 0;
int mergeSteps = 0;
int quickSteps = 0;

bool betterRank(Team a, Team b) {
    if (a.points != b.points)
        return a.points > b.points;

    if (a.wins != b.wins)
        return a.wins > b.wins;

    return a.losses < b.losses;
}

void displayTeams(vector<Team> teams) {
    if (teams.empty()) {
        cout << "\nNo teams available.\n";
        return;
    }

    cout << "\n--------------------------------------------------------------------------------\n";
    cout << left << setw(8) << "ID"
         << setw(18) << "Name"
         << setw(15) << "Sport"
         << setw(8) << "Wins"
         << setw(8) << "Losses"
         << setw(8) << "Points" << endl;
    cout << "--------------------------------------------------------------------------------\n";

    for (Team t : teams) {
        cout << left << setw(8) << t.id
             << setw(18) << t.name
             << setw(15) << t.sport
             << setw(8) << t.wins
             << setw(8) << t.losses
             << setw(8) << t.points << endl;
    }
}

int linearSearch(vector<Team> teams, int id) {
    for (int i = 0; i < teams.size(); i++) {
        if (teams[i].id == id)
            return i;
    }
    return -1;
}

void insertionSort(vector<Team>& teams) {
    insertionSteps = 0;

    for (int i = 1; i < teams.size(); i++) {
        Team key = teams[i];
        int j = i - 1;

        while (j >= 0 && betterRank(key, teams[j])) {
            insertionSteps++;
            teams[j + 1] = teams[j];
            j--;
        }

        insertionSteps++;
        teams[j + 1] = key;
    }
}

void merge(vector<Team>& teams, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<Team> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = teams[left + i];

    for (int j = 0; j < n2; j++)
        R[j] = teams[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        mergeSteps++;

        if (betterRank(L[i], R[j])) {
            teams[k] = L[i];
            i++;
        } else {
            teams[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        teams[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        teams[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(vector<Team>& teams, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        mergeSort(teams, left, mid);
        mergeSort(teams, mid + 1, right);

        merge(teams, left, mid, right);
    }
}

int partition(vector<Team>& teams, int low, int high) {
    Team pivot = teams[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        quickSteps++;

        if (betterRank(teams[j], pivot)) {
            i++;
            swap(teams[i], teams[j]);
        }
    }

    swap(teams[i + 1], teams[high]);
    return i + 1;
}

void quickSort(vector<Team>& teams, int low, int high) {
    if (low < high) {
        int pi = partition(teams, low, high);

        quickSort(teams, low, pi - 1);
        quickSort(teams, pi + 1, high);
    }
}

void sortById(vector<Team>& teams) {
    for (int i = 0; i < teams.size() - 1; i++) {
        for (int j = 0; j < teams.size() - i - 1; j++) {
            if (teams[j].id > teams[j + 1].id) {
                swap(teams[j], teams[j + 1]);
            }
        }
    }
}

int binarySearch(vector<Team> teams, int id) {
    sortById(teams);

    int low = 0;
    int high = teams.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (teams[mid].id == id)
            return mid;
        else if (teams[mid].id < id)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

void registerTeam(vector<Team>& teams) {
    Team t;

    cout << "\nEnter Team ID: ";
    cin >> t.id;

    if (linearSearch(teams, t.id) != -1) {
        cout << "Team ID already exists.\n";
        return;
    }       // person 1 from 1 till 196 

    cout << "Enter Team Name: ";
    cin >> t.name;

    cout << "Enter Sport: ";
    cin >> t.sport;

    t.wins = 0;
    t.losses = 0;
    t.points = 0;

    teams.push_back(t);

    cout << "Team registered successfully.\n";
}

void updateScore(vector<Team>& teams) {
    int id;
    cout << "\nEnter winning Team ID: ";
    cin >> id;

    int index = linearSearch(teams, id);

    if (index == -1) {
        cout << "Team not found.\n";
        return;
    }

    teams[index].wins++;
    teams[index].points += 2;

    cout << "Score updated successfully.\n";

    insertionSort(teams);

    cout << "Live ranking updated using Insertion Sort.\n";    // person 2 from 197 till 233 
    cout << "Insertion Sort steps: " << insertionSteps << endl;
}

void displayTop3(vector<Team> teams) {
    insertionSort(teams);

    cout << "\nTop 3 Teams:\n";

    for (int i = 0; i < teams.size() && i < 3; i++) {
        cout << i + 1 << ". " << teams[i].name
             << " | Points: " << teams[i].points
             << " | Wins: " << teams[i].wins << endl;
    }
}

void filterBySport(vector<Team> teams) {
    string sport;
    cout << "\nEnter sport name: ";
    cin >> sport;

    vector<Team> result;

    for (Team t : teams) {
        if (t.sport == sport) {
            result.push_back(t);
        }
    }

    displayTeams(result);
}

void searchTeamLinear(vector<Team> teams) {
    int id;
    cout << "\nEnter Team ID to search: ";
    cin >> id;

    int index = linearSearch(teams, id);

    if (index == -1)
        cout << "Team not found.\n";
    else {
        cout << "Team found using Linear Search:\n";
        vector<Team> oneTeam = {teams[index]};
        displayTeams(oneTeam);
    }
}

void searchTeamBinary(vector<Team> teams) {
    int id;
    cout << "\nEnter Team ID to search: ";
    cin >> id;

    sortById(teams);

    int low = 0;
    int high = teams.size() - 1;
    int foundIndex = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (teams[mid].id == id) {
            foundIndex = mid;
            break;
        } else if (teams[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    if (foundIndex == -1)
        cout << "Team not found.\n";
    else {
        cout << "Team found using Binary Search:\n";
        vector<Team> oneTeam = {teams[foundIndex]};
        displayTeams(oneTeam);
    }
}

void recordMatch(vector<Team>& teams) {
    int winnerId, loserId;
    cout << "\nEnter winning Team ID: ";
    cin >> winnerId;
    
    int winnerIndex = linearSearch(teams, winnerId);
    if (winnerIndex == -1) {
        cout << "Winning team not found.\n";
        return;
    }

    cout << "Enter losing Team ID: ";
    cin >> loserId;

    int loserIndex = linearSearch(teams, loserId);
    if (loserIndex == -1) {
        cout << "Losing team not found.\n";
        return;
    }

    if (winnerId == loserId) {
        cout << "A team cannot play against itself.\n";
        return;
    }

    teams[winnerIndex].wins++;
    teams[winnerIndex].points += 2;
    teams[loserIndex].losses++;

    cout << "Match recorded successfully.\n";

    insertionSort(teams);
    cout << "Live ranking updated using Insertion Sort.\n";
}

void teamStatistics(vector<Team> teams) {
    int id;
    cout << "\nEnter Team ID for statistics: ";
    cin >> id;

    int index = linearSearch(teams, id);

    if (index == -1) {
        cout << "Team not found.\n";
        return;
    }

    Team t = teams[index];
    int totalMatches = t.wins + t.losses;
    double winRate = (totalMatches == 0) ? 0.0 : ((double)t.wins / totalMatches) * 100.0;

    cout << "\n================ TEAM STATISTICS ================\n";
    cout << "Team Name: " << t.name << " (ID: " << t.id << ")\n";
    cout << "Sport: " << t.sport << "\n";
    cout << "Matches Played: " << totalMatches << "\n";
    cout << "Wins: " << t.wins << "\n";
    cout << "Losses: " << t.losses << "\n";
    cout << "Total Points: " << t.points << "\n";
    cout << "Win Rate: " << fixed << setprecision(2) << winRate << "%\n";
    cout << "=================================================\n";
}

void complexityReport() {
    cout << "\n================ COMPLEXITY REPORT ================\n";

    cout << "\n1. Linear Search\n";
    cout << "Best Case: O(1)\n";
    cout << "Average Case: O(n)\n";
    cout << "Worst Case: O(n)\n";
    cout << "Used when data is unsorted.\n";

    cout << "\n2. Binary Search\n";
    cout << "Best Case: O(1)\n";
    cout << "Average Case: O(log n)\n";
    cout << "Worst Case: O(log n)\n";     // person 3 from 234 till 326
    cout << "Works only on sorted data.\n";

    cout << "\n3. Insertion Sort\n";
    cout << "Best Case: O(n)\n";
    cout << "Average Case: O(n^2)\n";
    cout << "Worst Case: O(n^2)\n";
    cout << "Best for live leaderboard because data is nearly sorted after each match.\n";

    cout << "\n4. Merge Sort\n";
    cout << "Best Case: O(n log n)\n";
    cout << "Average Case: O(n log n)\n";
    cout << "Worst Case: O(n log n)\n";
    cout << "Best for end-of-day batch ranking because it gives guaranteed performance.\n";

    cout << "\n5. Quick Sort\n";
    cout << "Best Case: O(n log n)\n";
    cout << "Average Case: O(n log n)\n";
    cout << "Worst Case: O(n^2)\n";
    cout << "Used as fallback because it is fast on average but not guaranteed like Merge Sort.\n";

    cout << "\nBest choice for live updates: Insertion Sort\n";
    cout << "Best choice for batch ranking: Merge Sort\n";

    cout << "\n===================================================\n";
}

void addSampleTeams(vector<Team>& teams) {
    teams.push_back({101, "Lions", "Cricket", 3, 1, 6});
    teams.push_back({102, "Tigers", "Football", 2, 2, 4});
    teams.push_back({103, "Eagles", "Cricket", 4, 0, 8});
    teams.push_back({104, "Sharks", "Basketball", 1, 3, 2});
    teams.push_back({105, "Wolves", "Football", 3, 1, 6});
}

int main() {
    vector<Team> teams;
    int choice;

    addSampleTeams(teams);

    do {
        cout << "\n\n========= SPORTS LEADERBOARD ENGINE =========\n";
        cout << "1. Register Team\n";
        cout << "2. Display All Teams\n";
        cout << "3. Update Score After Match\n";
        cout << "4. Live Ranking using Insertion Sort\n";
        cout << "5. Batch Ranking using Merge Sort\n";
        cout << "6. Quick Sort Fallback Ranking\n";
        cout << "7. Search Team using Linear Search\n";
        cout << "8. Search Team using Binary Search\n";
        cout << "9. Display Top 3 Teams\n";
        cout << "10. Filter Teams by Sport\n";
        cout << "11. Complexity Report\n";
        cout << "12. Record a Match (Head-to-Head)\n";
        cout << "13. Team Statistics & Win Percentage\n";
        cout << "14. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                registerTeam(teams);
                break;

            case 2:
                displayTeams(teams);
                break;

            case 3:
                updateScore(teams);
                break;

            case 4:
                insertionSort(teams);
                cout << "\nLive Ranking using Insertion Sort:\n";
                displayTeams(teams);
                cout << "Insertion Sort steps: " << insertionSteps << endl;
                break;

            case 5:
                mergeSteps = 0;
                mergeSort(teams, 0, teams.size() - 1);
                cout << "\nBatch Ranking using Merge Sort:\n";
                displayTeams(teams);
                cout << "Merge Sort steps: " << mergeSteps << endl;
                break;

            case 6:
                quickSteps = 0;
                quickSort(teams, 0, teams.size() - 1);
                cout << "\nRanking using Quick Sort Fallback:\n";
                displayTeams(teams);
                cout << "Quick Sort steps: " << quickSteps << endl;
                break;

            case 7:
                searchTeamLinear(teams);
                break;

            case 8:
                searchTeamBinary(teams);
                break;

            case 9:
                displayTop3(teams);
                break;

            case 10:
                filterBySport(teams);
                break;

            case 11:
                complexityReport();
                break;

            case 12:
                recordMatch(teams);
                break;

            case 13:
                teamStatistics(teams);
                break;

            case 14:
                cout << "Exiting project.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 14);

    return 0;
}           // person 4 from 327 till 451 