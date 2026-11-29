// Author: Sankalp (Member C)
// Purpose: Check department loading, input, traversals, and statistics.

#include "DepartmentTree.h"
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Read a starter file without changing its line endings.
string readFile(const string& path)
{
    ifstream file(path.c_str(), ios::binary);
    ostringstream contents;
    contents << file.rdbuf();
    return contents.str();
}

// Keep line breaks readable in the test record.
string oneLine(const string& text)
{
    string result;
    for (char letter : text)
    {
        result += letter == '\n' ? "\\n" : string(1, letter);
    }
    return result;
}

// Use the department methods directly with test input and captured output.
string runTest(const string& dataset, const string& commands)
{
    istringstream input(commands);
    ostringstream output;
    streambuf* oldInput = cin.rdbuf(input.rdbuf());
    streambuf* oldOutput = cout.rdbuf(output.rdbuf());
    cin.clear();

    DepartmentTree tree;
    tree.loadDepartments(dataset);
    int option;
    string name;
    while (cin >> option)
    {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        switch (option)
        {
            case 9: tree.addDepartmentFromInput(); break;
            case 10:
                getline(cin, name);
                tree.searchDepartment(name);
                break;
            case 11: tree.displayHierarchy(); break;
            case 12: tree.displayPreorder(); break;
            case 13: tree.displayPostorder(); break;
            case 14: tree.displayLevelOrder(); break;
            case 15: tree.displayStatistics(); break;
        }
    }

    cin.rdbuf(oldInput);
    cout.rdbuf(oldOutput);
    cin.clear();
    return output.str();
}

struct TestCase
{
    string description;
    string dataset;
    string commands;
    vector<string> expected;
    vector<string> forbidden = {};
};

// Show expected and actual results, then return whether the test passed.
bool check(const string& number, const TestCase& test)
{
    string output = runTest(test.dataset, test.commands);
    bool passed = true;
    cout << '\n' << number << ". " << test.description << '\n';
    cout << "Input: " << test.dataset << "; "
         << (test.commands.empty() ? "load only" : oneLine(test.commands)) << '\n';
    for (const string& expected : test.expected)
    {
        size_t position = output.find(expected);
        cout << "Expected: " << oneLine(expected) << '\n';
        if (position == string::npos)
        {
            passed = false;
            cout << "Actual: Required output not found.\n";
        }
        else
        {
            cout << "Actual: " << oneLine(output.substr(position, expected.size())) << '\n';
        }
    }
    for (const string& forbidden : test.forbidden)
    {
        bool absent = output.find(forbidden) == string::npos;
        passed = passed && absent;
        cout << "Must not appear: " << forbidden << '\n';
        cout << "Actual: " << (absent ? "Absent" : "Present") << '\n';
    }
    cout << "Result: " << (passed ? "PASS" : "FAIL") << '\n';
    return passed;
}

// Format a test number without extra formatting libraries.
string testNumber(const string& prefix, int number)
{
    return prefix + (number < 10 ? "0" : "") + to_string(number);
}

// Run from the project root. Expected values below describe test data only.
int main()
{
    const string sample = "data";
    const string fixtures = "testdata/member_c";
    const string empty = fixtures + "/empty";
    const string root = fixtures + "/root_only";
    const string branching = fixtures + "/branching";
    const string invalid = fixtures + "/validation";
    vector<string> starterFiles = {"data/buildings.txt", "data/connections.txt",
                                   "data/facilities.txt", "data/departments.txt"};
    vector<string> originalData;
    for (const string& path : starterFiles)
    {
        ifstream file(path.c_str());
        if (!file.is_open())
        {
            cerr << "Run from the project root; cannot open " << path << '\n';
            return 2;
        }
        originalData.push_back(readFile(path));
    }

    const string preorder = "Preorder: University -> College of Engineering -> Computer Science -> "
        "Electrical Engineering -> College of Science -> Mathematics -> Physics";
    const string hierarchy = "University\n    College of Engineering\n        Computer Science\n"
        "        Electrical Engineering\n    College of Science\n"
        "        Mathematics\n        Physics";
    vector<TestCase> tests = {
        {"Load sample tree", sample, "", {"departments.txt: 7 accepted, 0 rejected"}},
        {"Blank lines, comments, CRLF and outer whitespace", invalid, "",
            {"departments.txt: 10 accepted, 9 rejected"}},
        {"Wrong field counts", invalid, "",
            {"line 16: wrong number of fields", "line 17: wrong number of fields"}},
        {"Missing departments file", fixtures + "/missing", "15\n\n",
            {"cannot open file \"departments.txt\"", "Total departments: 0"}},
        {"Invalid first root", invalid, "",
            {"line 3: the first department must be the root with parent NONE"}},
        {"Unknown parent in file", invalid, "", {"line 12: unknown parent \"Missing\""}},
        {"Parent appears later", invalid, "", {"line 18: unknown parent \"Later Parent\""}},
        {"Second root", invalid, "", {"line 13: only the first department can use NONE"}},
        {"Case-insensitive duplicate", invalid, "", {"line 11: duplicate department \"computer science\""}},
        {"Empty required fields", invalid, "", {"line 14: field 2 is empty", "line 15: field 1 is empty"}},
        {"Empty hierarchy and preorder", empty, "11\n\n12\n\n", {"No departments are loaded."}},
        {"Add root without parent prompt", empty, "9\nSchool\n\n10\nSchool\n\n",
            {"Department added: School", "Parent: None", "Depth: 0"}, {"Parent department:"}},
        {"Root-only search", root, "10\nSchool\n\n", {"Parent: None", "Direct children: 0", "Depth: 0"}},
        {"Root-only hierarchy and preorder", root, "11\n\n12\n\n", {"\nSchool\n", "Preorder: School"}},
        {"Add department", sample, "9\nBiology\nUniversity\n\n10\nBiology\n\n",
            {"Department added: Biology", "Parent: University", "Depth: 1"}},
        {"Add unknown parent leaves tree unchanged", sample, "9\nBiology\nMissing\n\n15\n\n",
            {"Error: unknown parent \"Missing\"", "Total departments: 7"}},
        {"Add duplicate leaves tree unchanged", sample, "9\nuniversity\nUniversity\n\n15\n\n",
            {"Error: duplicate department \"university\"", "Total departments: 7"}},
        {"Search root", sample, "10\nUniversity\n\n", {"Parent: None", "Direct children: 2", "Depth: 0"}},
        {"Search child", sample, "10\nComputer Science\n\n",
            {"Parent: College of Engineering", "Direct children: 0", "Depth: 2"}},
        {"Case and outer spaces in search", sample, "10\n computer SCIENCE \n\n", {"Department: Computer Science"}},
        {"Missing department", sample, "10\nMissing\n\n", {"Department \"Missing\" was not found."}},
        {"Name with spaces", sample, "9\nData Science\nCollege of Science\n\n10\nData Science\n\n",
            {"Department added: Data Science", "Department: Data Science", "Depth: 2"}},
        {"Blank add and search names", sample, "9\n\n\n10\n\n\n", {"Error: department name cannot be blank."}},
        {"Blank parent", sample, "9\nBiology\n\n\n15\n\n", {"Error: parent name is empty", "Total departments: 7"}},
        {"Four-space hierarchy", sample, "11\n\n", {hierarchy}},
        {"Preorder in sibling insertion order", sample, "12\n\n", {preorder}},
        {"More than two children", sample, "9\nBiology\nUniversity\n\n10\nUniversity\n\n", {"Direct children: 3"}},
        {"Memory-only addition is gone after restart", sample, "10\nBiology\n\n", {"Department \"Biology\" was not found."}},
        {"Recovery after failed addition", sample, "9\nBiology\nMissing\n\n10\nUniversity\n\n",
            {"Error: unknown parent \"Missing\"", "Department: University"}}
    };

    int total = 0;
    int failures = 0;
    for (const TestCase& test : tests)
    {
        total++;
        if (!check(testNumber("MC", total), test))
        {
            failures++;
        }
    }

    struct FinalCase
    {
        string dataset;
        string postorder;
        string levelOrder;
        int count;
        int leaves;
        string height;
        int children;
    };
    vector<FinalCase> finalCases = {
        {sample, "Computer Science -> Electrical Engineering -> College of Engineering -> Mathematics -> Physics -> College of Science -> University",
            "University -> College of Engineering -> College of Science -> Computer Science -> Electrical Engineering -> Mathematics -> Physics", 7, 4, "2", 2},
        {empty, "", "", 0, 0, "N/A", 0},
        {root, "School", "School", 1, 1, "0", 0},
        {branching, "Last -> Deep -> First -> Second -> Third -> Root",
            "Root -> First -> Second -> Third -> Deep -> Last", 6, 3, "3", 3}
    };
    int finalNumber = 0;
    for (const FinalCase& test : finalCases)
    {
        string name = test.dataset;
        vector<TestCase> checks = {
            {name + " Postorder", test.dataset, "13\n\n",
                {test.postorder.empty() ? "No departments are loaded." : "Postorder: " + test.postorder}},
            {name + " Level-order", test.dataset, "14\n\n",
                {test.levelOrder.empty() ? "No departments are loaded." : "Level-order: " + test.levelOrder}},
            {name + " statistics", test.dataset, "15\n\n",
                {"Total departments: " + to_string(test.count), "Leaf departments: " + to_string(test.leaves),
                 "Tree height: " + test.height}}
        };
        for (const TestCase& item : checks)
        {
            total++;
            if (!check(testNumber("FC", ++finalNumber), item))
            {
                failures++;
            }
        }
    }

    // The separate Final rubric also requires the maximum child count.
    for (const FinalCase& test : finalCases)
    {
        total++;
        TestCase item = {test.dataset + " maximum children (rubric)",
            test.dataset, "15\n\n", {"Maximum children: " + to_string(test.children)}};
        if (!check(testNumber("FC", ++finalNumber), item))
        {
            failures++;
        }
    }

    bool unchanged = true;
    for (size_t i = 0; i < starterFiles.size(); i++)
    {
        if (readFile(starterFiles[i]) != originalData[i])
        {
            unchanged = false;
        }
    }
    total++;
    failures += !unchanged;
    cout << "\nMC30. Starter files unchanged after all tests\n";
    cout << "Input: Compare data/*.txt bytes before and after the tests\n";
    cout << "Expected: All starter files match\n";
    cout << "Actual: " << (unchanged ? "All starter files match" : "A starter file changed") << '\n';
    cout << "Result: " << (unchanged ? "PASS" : "FAIL") << '\n';
    cout << "\nSummary: " << total - failures << '/' << total
         << " passed; " << failures << " failed.\n";
    return failures == 0 ? 0 : 1;
}
