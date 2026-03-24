#include "MovieCollection.hpp"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

MovieCollection::MovieCollection() {
    //TODO
    root = nullptr;
}

MovieCollection::~MovieCollection() {
    //TODO
    destroyTree(root);
    root = nullptr;
}

void MovieCollection::destroyTree(Movie* currNode) {
    if (currNode == nullptr) {
        return;
    }

    destroyTree(currNode->left);
    destroyTree(currNode->right);
    delete currNode;
}

void MovieCollection::addMovie(string movieName, string director, string genre) {
    //TODO
    Movie* newMovie = new Movie(movieName, director, genre);

    if (root == nullptr) {
        root = newMovie;
        return;
    }

    Movie* currNode = root;

    while (currNode != nullptr) {
        if (movieName < currNode->movieName) {
            if (currNode->left == nullptr) {
                currNode->left = newMovie;
                return;
            }
            currNode = currNode->left;
        }
        else {
            if (currNode->right == nullptr) {
                currNode->right = newMovie;
                return;
            }
            currNode = currNode->right;
        }
    }
}

void MovieCollection::showMovieCollection() {
    //TODO
    if (root == nullptr) {
        cout << "Collection is empty." << endl;
        return;
    }

    showMovieCollectionHelper(root);
}

void MovieCollection::showMovieCollectionHelper(Movie* currNode) {
    if (currNode == nullptr) {
        return;
    }

    showMovieCollectionHelper(currNode->left);

    cout << "MOVIE: " << currNode->movieName
         << " DIRECTOR: " << currNode->director
         << " GENRE: " << currNode->genre << endl;

    showMovieCollectionHelper(currNode->right);
}

void MovieCollection::showMovie(string movieName) {
    //TODO
    Movie* currNode = root;

    while (currNode != nullptr) {
        if (movieName == currNode->movieName) {
            cout << "Movie:" << endl;
            cout << "==================" << endl;
            cout << "Name :" << currNode->movieName << endl;
            cout << "Director :" << currNode->director << endl;
            cout << "Genre :" << currNode->genre << endl;
            return;
        }
        else if (movieName < currNode->movieName) {
            currNode = currNode->left;
        }
        else {
            currNode = currNode->right;
        }
    }

    cout << "Movie not found." << endl;
}

void MovieCollection::showMoviesByDirector(string director) {
    //TODO
    cout << "Movies Directed By: " << director << endl;
    showMoviesByDirectorHelper(root, director);
}

void MovieCollection::showMoviesByDirectorHelper(Movie* currNode, string director) {
    if (currNode == nullptr) {
        return;
    }

    showMoviesByDirectorHelper(currNode->right, director);

    if (currNode->director == director) {
        cout << currNode->movieName << " GENRE: " << currNode->genre << endl;
    }

    showMoviesByDirectorHelper(currNode->left, director);
}

void MovieCollection::printLeaves()
{
    // TODO
    printLeavesHelper(root);
}

void MovieCollection::printLeavesHelper(Movie* currNode) {
    if (currNode == nullptr) {
        return;
    }

    printLeavesHelper(currNode->left);

    if (currNode->left == nullptr && currNode->right == nullptr) {
        cout << "MOVIE: " << currNode->movieName
             << " DIRECTOR: " << currNode->director
             << " GENRE: " << currNode->genre << endl;
    }

    printLeavesHelper(currNode->right);
}

int MovieCollection::getHeightOfMovieCollection() {
    //TODO
    return getHeightHelper(root);
}

int MovieCollection::getHeightHelper(Movie* currNode) {
    if (currNode == nullptr) {
        return 0;
    }

    int leftHeight = getHeightHelper(currNode->left);
    int rightHeight = getHeightHelper(currNode->right);

    if (leftHeight > rightHeight) {
        return leftHeight + 1;
    }
    else {
        return rightHeight + 1;
    }
}