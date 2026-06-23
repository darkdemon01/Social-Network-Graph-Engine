# Social Network Graph Engine

## Overview
This repository contains a lightweight, high-performance C++ implementation of a social network backend engine. The system models users, friendships, and user-generated posts using a combination of Graph data structures and self-balancing binary search trees. 

## Features & Data Structures
* **User & Graph Management:** Built on top of a graph using `std::unordered_map` and `std::unordered_set` for $O(1)$ average time complexity for user lookups and relationship checks.
* **Smart Memory Management:** Utilizes modern C++ `std::unique_ptr` paradigms to prevent memory leaks during runtime.
* **Chronological Post Storage (AVL Tree):** Each user's posts are stored in a custom AVL Tree implementation, dynamically self-balancing based on chronological timestamps. This allows for efficient querying of a user's $n$-most recent posts.
* **Degree of Separation (BFS):** Implements Breadth-First Search to calculate the shortest path (degrees of separation) between any two users in the network.
* **Friend Suggestions:** An algorithmic recommendation system that analyzes overlapping graph edges to suggest new connections based on the highest count of mutual friends.

## Commands Supported (via Standard Input)
The engine processes the following string commands via `stdin`:
* `ADD USER <username>`: Creates a new node in the graph.
* `ADD FRIEND <user1> <user2>`: Creates a bidirectional undirected edge between two users.
* `ADD POST <user> "<content>"`: Inserts a timestamped post into the user's AVL tree.
* `LIST FRIENDS <user>`: Returns an alphabetical list of a user's direct connections.
* `SUGGEST FRIENDS <user> <n>`: Returns top $n$ suggested friends based on mutual connections.
* `DEGREES OF SEPARATION <user1> <user2>`: Calculates the shortest path between two nodes.
* `OUTPUT POSTS <user> <n>`: Retrieves the $n$ most recent posts for a user.

## Compilation and Execution
To compile this project, ensure you have a standard C++ compiler installed (e.g., GCC/G++).

```bash
# Compile using C++14 or higher
g++ -std=c++14 main.cpp -o social_engine

# Run the executable
./social_engine