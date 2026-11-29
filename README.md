# Movie Database

A data structures course project for organizing movies, genres, and cast
information.

## Overview

The application uses three linked data structures to organize a movie
database:

- **Doubly linked list:** Stores each genre and points to the movie list for
  that genre.
- **Singly linked list:** Stores the movies within a genre, along with each
  movie's title, synopsis, and director.
- **Binary search tree:** Stores the cast of each movie in alphabetical
  order.

## Data Model

```text
Doubly Linked List
└── Genre
    └── Singly Linked List
        └── Movie
            ├── Title
            ├── Synopsis
            ├── Director
            └── Binary Search Tree
                └── Cast members
```

The doubly linked list node stores the genre name and a pointer to a singly
linked list containing that genre's movies. Each singly linked list node
stores the movie information and a pointer to a binary search tree containing
the movie's cast.

## Implemented Structures

| Structure | Purpose |
| --- | --- |
| Doubly linked list (`DLList`) | Navigates between genres |
| Doubly linked list node (`DLLNode`) | Stores a genre and its movie list |
| Singly linked list (`SLList`) | Holds movies in a genre |
| Singly linked list node (`SLNode`) | Stores movie details and cast data |
| Binary search tree (`BSTree`) | Keeps cast members alphabetically ordered |

## Contributors

This project was developed as a group assignment for a Data Structures class.
