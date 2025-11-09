/*
===============================================================================
Project Title: Linux File Explorer
Language: C++17
Author: Hitesh Kumar Panda
Description: Console-based file explorer for Linux.
             Supports file listing, navigation, copy, rename, delete,
             search, and permission display.
===============================================================================
*/

#include <iostream>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstring>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

// Utility function to get file permissions as a string
string getPermissions(mode_t mode) {
    string perms;
    perms += (S_ISDIR(mode)) ? 'd' : '-';
    perms += (mode & S_IRUSR) ? 'r' : '-';
    perms += (mode & S_IWUSR) ? 'w' : '-';
    perms += (mode & S_IXUSR) ? 'x' : '-';
    perms += (mode & S_IRGRP) ? 'r' : '-';
    perms += (mode & S_IWGRP) ? 'w' : '-';
    perms += (mode & S_IXGRP) ? 'x' : '-';
    perms += (mode & S_IROTH) ? 'r' : '-';
    perms += (mode & S_IWOTH) ? 'w' : '-';
    perms += (mode & S_IXOTH) ? 'x' : '-';
    return perms;
}

// Function to list files in current directory
void listFiles(const string &path) {
    DIR *dir;
    struct dirent *entry;
    struct stat fileStat;

    dir = opendir(path.c_str());
    if (!dir) {
        perror("opendir");
        return;
    }

    cout << left << setw(25) << "Name" << setw(12) << "Size(Bytes)" << setw(12) << "Type" << "Permissions" << endl;
    cout << string(65, '-') << endl;

    while ((entry = readdir(dir)) != NULL) {
        string name = entry->d_name;
        string fullPath = path + "/" + name;
        stat(fullPath.c_str(), &fileStat);

        string type = S_ISDIR(fileStat.st_mode) ? "DIR" : "FILE";
        cout << left << setw(25) << name
             << setw(12) << fileStat.st_size
             << setw(12) << type
             << getPermissions(fileStat.st_mode) << endl;
    }

    closedir(dir);
}

// Function to change current directory
void changeDirectory(string &currentPath, const string &newDir) {
    string targetPath;
    if (newDir == "..") {
        size_t pos = currentPath.find_last_of('/');
        if (pos != string::npos) currentPath = currentPath.substr(0, pos);
    } else {
        targetPath = currentPath + "/" + newDir;
        if (chdir(targetPath.c_str()) == 0)
            currentPath = targetPath;
        else
            perror("chdir");
    }
}

// Function to copy a file
void copyFile(const string &src, const string &dest) {
    ifstream in(src, ios::binary);
    ofstream out(dest, ios::binary);
    if (!in || !out) {
        cerr << "Error opening files for copy." << endl;
        return;
    }
    out << in.rdbuf();
    cout << "Copied successfully." << endl;
}

// Function to delete a file
void deleteFile(const string &filePath) {
    if (remove(filePath.c_str()) == 0)
        cout << "Deleted successfully." << endl;
    else
        perror("remove");
}

// Function to rename a file
void renameFile(const string &oldName, const string &newName) {
    if (rename(oldName.c_str(), newName.c_str()) == 0)
        cout << "Renamed successfully." << endl;
    else
        perror("rename");
}

// Recursive search function
void searchFile(const string &basePath, const string &target) {
    DIR *dir = opendir(basePath.c_str());
    if (!dir) return;

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        string path = basePath + "/" + entry->d_name;
        if (strstr(entry->d_name, target.c_str()))
            cout << "Found: " << path << endl;

        struct stat fileStat;
        stat(path.c_str(), &fileStat);
        if (S_ISDIR(fileStat.st_mode))
            searchFile(path, target);
    }
    closedir(dir);
}

// Main menu loop
int main() {
    string currentPath = ".";
    string command;

    cout << "============================\n";
    cout << "  Linux File Explorer (C++)\n";
    cout << "============================\n";
    cout << "Type 'help' to see available commands.\n\n";

    while (true) {
        cout << "[" << currentPath << "]$ ";
        getline(cin, command);

        if (command == "exit") break;
        else if (command == "ls") listFiles(currentPath);
        else if (command.rfind("cd ", 0) == 0) changeDirectory(currentPath, command.substr(3));
        else if (command.rfind("cp ", 0) == 0) {
            size_t pos = command.find(' ', 3);
            if (pos != string::npos)
                copyFile(command.substr(3, pos - 3), command.substr(pos + 1));
            else cout << "Usage: cp <source> <destination>\n";
        }
        else if (command.rfind("rm ", 0) == 0) deleteFile(command.substr(3));
        else if (command.rfind("mv ", 0) == 0) {
            size_t pos = command.find(' ', 3);
            if (pos != string::npos)
                renameFile(command.substr(3, pos - 3), command.substr(pos + 1));
            else cout << "Usage: mv <old> <new>\n";
        }
        else if (command.rfind("search ", 0) == 0) searchFile(currentPath, command.substr(7));
        else if (command == "help") {
            cout << "\nAvailable Commands:\n";
            cout << " ls                 -> List files in current directory\n";
            cout << " cd <dir>           -> Change directory\n";
            cout << " cp <src> <dest>    -> Copy file\n";
            cout << " rm <file>          -> Delete file\n";
            cout << " mv <old> <new>     -> Rename file\n";
            cout << " search <name>      -> Search file recursively\n";
            cout << " exit               -> Quit program\n";
            cout << endl;
        }
        else cout << "Invalid command. Type 'help' for commands.\n";
    }

    cout << "Exiting File Explorer. Goodbye!\n";
    return 0;
}
