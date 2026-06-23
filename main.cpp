#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <queue>
#include <sstream>
#include <algorithm>
#include <chrono>
#include <cctype>
#include <memory> // Added for modern smart pointers

using namespace std;

/* ---------------- Helper: convert string to lowercase ---------------- */
string toLowerCase(const string& s) {
    string res = s;
    for (auto& ch : res) ch = (char)tolower((unsigned char)ch);
    return res;
}

/* ------------------- Structure to represent a Post ------------------- */
struct Post {
    long long timestamp;
    string content;
    Post(long long t, const string& c) : timestamp(t), content(c) {}
};

/* ------------------- Node for AVL Tree (to store posts) ------------------- */
struct AVLNode {
    Post post;
    int height;
    AVLNode* left;
    AVLNode* right;
    AVLNode(long long t, const string& c)
        : post(t, c), height(1), left(nullptr), right(nullptr) {}
};

/* ------------------- AVL Tree Implementation ------------------- */
class AVLTree {
    AVLNode* root = nullptr;

    int height(AVLNode* n) { return n ? n->height : 0; }
    int getBalance(AVLNode* n) { return n ? height(n->left) - height(n->right) : 0; }

    void updateHeight(AVLNode* n) {
        if (n) n->height = 1 + max(height(n->left), height(n->right));
    }

    AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    AVLNode* insertRec(AVLNode* node, long long t, const string& c) {
        if (!node) return new AVLNode(t, c);

        if (t < node->post.timestamp)
            node->left = insertRec(node->left, t, c);
        else
            node->right = insertRec(node->right, t, c);

        updateHeight(node);

        int balanceFactor = getBalance(node);
        
        // Left Left Case
        if (balanceFactor > 1 && t < node->left->post.timestamp)
            return rotateRight(node);
        // Right Right Case
        if (balanceFactor < -1 && t > node->right->post.timestamp)
            return rotateLeft(node);
        // Left Right Case
        if (balanceFactor > 1 && t > node->left->post.timestamp) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        // Right Left Case
        if (balanceFactor < -1 && t < node->right->post.timestamp) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    void reverseInorder(AVLNode* node, vector<Post>& out) const {
        if (!node) return;
        reverseInorder(node->right, out);
        out.push_back(node->post);
        reverseInorder(node->left, out);
    }

    void destroyTree(AVLNode* n) {
        if (!n) return;
        destroyTree(n->left);
        destroyTree(n->right);
        delete n;
    }

public:
    ~AVLTree() { destroyTree(root); }

    void insert(long long t, const string& c) {
        root = insertRec(root, t, c);
    }

    vector<Post> getRecent(int n) const {
        vector<Post> v;
        reverseInorder(root, v);
        if (n < 0 || n > (int)v.size()) return v;
        return vector<Post>(v.begin(), v.begin() + n);
    }
};

/* ------------------- User and Graph structures ------------------- */
struct User {
    string username;
    AVLTree posts;
    unordered_set<string> friends;
    User(const string& u) : username(u) {}
};

class Graph {
    // Upgraded to unique_ptr to automatically handle memory deallocation
    unordered_map<string, unique_ptr<User>> users;

public:
    void addUser(string u) {
        u = toLowerCase(u);
        if (users.find(u) == users.end()) {
            users[u] = make_unique<User>(u);
        }
    }

    void addFriend(string a, string b) {
        a = toLowerCase(a);
        b = toLowerCase(b);
        if (users.find(a) == users.end() || users.find(b) == users.end() || a == b) return;
        users[a]->friends.insert(b);
        users[b]->friends.insert(a);
    }

    vector<string> listFriends(string u) const {
        u = toLowerCase(u);
        vector<string> res;
        if (users.find(u) == users.end()) return res;
        res.assign(users.at(u)->friends.begin(), users.at(u)->friends.end());
        sort(res.begin(), res.end());
        return res;
    }

    vector<string> suggestFriends(string u, int n) const {
        u = toLowerCase(u);
        vector<string> res;
        if (users.find(u) == users.end() || n <= 0) return res;

        const User* me = users.at(u).get();
        unordered_map<string, int> mutualCount;

        for (const auto& f : me->friends) {
            const User* friendUser = users.at(f).get();
            for (const auto& fof : friendUser->friends) {
                if (fof == u || me->friends.count(fof)) continue;
                mutualCount[fof]++;
            }
        }

        vector<pair<string, int>> candidates(mutualCount.begin(), mutualCount.end());
        sort(candidates.begin(), candidates.end(), [](const pair<string, int>& A, const pair<string, int>& B) {
            if (A.second != B.second) return A.second > B.second;
            return A.first < B.first;
        });

        for (int i = 0; i < (int)candidates.size() && (int)res.size() < n; ++i) {
            res.push_back(candidates[i].first);
        }
        return res;
    }

    int degrees(string a, string b) const {
        a = toLowerCase(a);
        b = toLowerCase(b);
        if (users.find(a) == users.end() || users.find(b) == users.end()) return -1;
        if (a == b) return 0;

        queue<pair<string, int>> q;
        unordered_set<string> visited;
        q.push({a, 0});
        visited.insert(a);

        while (!q.empty()) {
            string current = q.front().first;
            int dist = q.front().second;
            q.pop();

            for (const auto& f : users.at(current)->friends) {
                if (f == b) return dist + 1;
                if (visited.find(f) == visited.end()) {
                    visited.insert(f);
                    q.push({f, dist + 1});
                }
            }
        }
        return -1; 
    }

    void addPost(string u, string content, long long ts) {
        u = toLowerCase(u);
        if (users.find(u) == users.end()) return;
        users[u]->posts.insert(ts, content);
    }

    vector<Post> getPosts(string u, int n) const {
        u = toLowerCase(u);
        if (users.find(u) == users.end()) return {};
        return users.at(u)->posts.getRecent(n);
    }
};

/* ------------------- Misc utilities ------------------- */
long long nowMillis() {
    using namespace chrono;
    return duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
}

string extractQuoted(const string& line) {
    size_t firstQuote = line.find('"');
    size_t lastQuote = line.rfind('"');
    if (firstQuote != string::npos && lastQuote != string::npos && firstQuote < lastQuote)
        return line.substr(firstQuote + 1, lastQuote - firstQuote - 1);
    return "";
}

/* ------------------- Main Function ------------------- */
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Graph g;
    string line;

    while (getline(cin, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        string cmd;
        iss >> cmd;

        if (cmd == "ADD") {
            string sub; iss >> sub;
            if (sub == "USER") {
                string user; iss >> user;
                g.addUser(user);
            } else if (sub == "FRIEND") {
                string u, v; iss >> u >> v;
                g.addFriend(u, v);
            } else if (sub == "POST") {
                string user; iss >> user;
                string content = extractQuoted(line);
                g.addPost(user, content, nowMillis());
            }
        } else if (cmd == "LIST") {
            string sub; iss >> sub;
            if (sub == "FRIENDS") {
                string user; iss >> user;
                auto friends = g.listFriends(user);
                for (const auto& f : friends) cout << f << "\n";
            }
        } else if (cmd == "SUGGEST") {
            string sub; iss >> sub;
            if (sub == "FRIENDS") {
                string user; int n; iss >> user >> n;
                auto suggestions = g.suggestFriends(user, n);
                for (const auto& s : suggestions) cout << s << "\n";
            }
        } else if (cmd == "DEGREES") {
            string of, sep, u, v;
            iss >> of >> sep >> u >> v;
            cout << g.degrees(u, v) << "\n";
        } else if (cmd == "OUTPUT") {
            string sub; iss >> sub;
            if (sub == "POSTS") {
                string user; int n; iss >> user >> n;
                auto posts = g.getPosts(user, n);
                for (const auto& p : posts) cout << p.content << "\n";
            }
        }
    }

    return 0;
}