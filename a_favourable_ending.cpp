// I've been tasked with finding the number of favorable endings from a specific page number in a choose your own adventure novel.
// Starting from page one, this program recusively calculates how many good endings there are. This is alogrithmically a tree, and each node has three children nodes (other page options).
// We continue looking through each potential combination and path until reaching a favorable (1) or catastropic (0) ending.
// The favorable endings are added to return the correct number of unique stories with favorable endings.

// include c++ libraries
#include <bits/stdc++.h>
using namespace std;

// a dictionary that stores page numbers as keys and the three pages you can continue to next as the value (vector)
unordered_map<int, vector<int>> graph;

// a dictionary that stores the page number as keys and if its an ending or not as the value
// ending[page] = 1 if favorable
// ending[page] = 0 if catastrophic
unordered_map<int, int> ending;

// a variable that stores the page number as the key and the number favorable endings as the value
unordered_map<int, long long> memo;


// function that calculates how many favorable endings can be reached from a specific page
long long dp(int page) {

    // if already computed, return it
    if (memo.count(page)) 
        return memo[page];

    // if this is a terminal page
    if (ending.count(page)) {
        return ending[page];  // 1 or 0
    }

    // variable to count num of favorable endings from all children pages
    long long total = 0;

    // loop over three next page choices and recursively call dp to count favorable endings
    for (int nextPage : graph[page]) {
        total += dp(nextPage);
    }

    // save the result and return total
    memo[page] = total;
    return total;
}

int main() {

    // improves reading/writing speed
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // t is number of test cases
    int t;
    cin >> t;

    while (t--) {

        // numbers of sections (pages) in current book
        int n;
        cin >> n;

        // clear all previous maps
        graph.clear();
        ending.clear();
        memo.clear();

        for (int i = 0; i < n; i++) {

            // read page number
            int page;
            cin >> page;

            // read next token (can be favorable ending, catastrophic ending, or next 3 page nums)
            string nextToken;
            cin >> nextToken;

            if (nextToken == "favourably") {
                ending[page] = 1;
            } 
            else if (nextToken == "catastrophically") {
                ending[page] = 0;
            } 
            else {
                // nextToken is actually a page number
                int a = stoi(nextToken); // convert to int
                int b, c;
                cin >> b >> c;
                // save next three page nums to graph
                graph[page] = {a, b, c};
            }
        }

        // compute favorable endings (from page 1)
        cout << dp(1) << "\n";
    }

    return 0;
}