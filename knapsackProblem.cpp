/*
 ╔══════════════════════════════════════════════════════════════════════╗
 ║        BRANCH AND BOUND — 0/1 KNAPSACK PROBLEM SOLVER               ║
 ║        Visualisasi Pohon Pencarian & Analisis Lengkap               ║
 ╚══════════════════════════════════════════════════════════════════════╝
*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>
#include <string>
#include <sstream>
#include <cmath>
#include <climits>

using namespace std;

// ─── ANSI Color Codes ───────────────────────────────────────────────────────
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define DIM     "\033[2m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define BG_DARK "\033[48;5;234m"
#define BG_BLUE "\033[48;5;17m"
#define ORANGE  "\033[38;5;208m"

// ─── Data Structures ────────────────────────────────────────────────────────
struct Item {
    int id, weight, value;
    double ratio; // value/weight ratio
};

struct Node {
    int level;        // level di pohon (item ke-berapa yg dipertimbangkan)
    int weight;       // berat kumulatif
    int value;        // nilai kumulatif
    double bound;     // upper bound
    vector<int> taken; // item yang diambil
    int nodeId;
    int parentId;
    bool isPruned;
    bool isSolution;
    char decision;    // 'R' = root, 'Y' = ambil, 'N' = tidak ambil
};

// ─── Tree Visualization Node ─────────────────────────────────────────────
struct TreeNode {
    int id, parentId, level;
    int weight, value;
    double bound;
    bool pruned;
    bool optimal;
    char decision;
    vector<int> children;
};

// ─── Global Variables ────────────────────────────────────────────────────
vector<Item> items;
int capacity;
int bestValue = 0;
vector<int> bestItems;
vector<TreeNode> tree;
int nodeCounter = 0;
int prunedCount = 0;
int exploredCount = 0;

// ─── Helper: print horizontal line ──────────────────────────────────────
void printLine(char ch = '─', int len = 70, string color = WHITE) {
    cout << color;
    for (int i = 0; i < len; i++) cout << ch;
    cout << RESET << "\n";
}

// ─── Helper: center text ─────────────────────────────────────────────────
string centerText(string text, int width) {
    int padding = (width - (int)text.size()) / 2;
    if (padding < 0) padding = 0;
    return string(padding, ' ') + text + string(padding, ' ');
}

// ─── Header Banner ───────────────────────────────────────────────────────
void printBanner() {
    cout << "\n";
    cout << CYAN << BOLD;
    printLine('═', 70, CYAN);
    cout << "║" << centerText("🎒  BRANCH AND BOUND — 0/1 KNAPSACK  🎒", 68) << "║\n";
    cout << "║" << centerText("Visualisasi Pohon Pencarian Lengkap", 68) << "║\n";
    printLine('═', 70, CYAN);
    cout << RESET << "\n";
}

// ─── Print Items Table ────────────────────────────────────────────────────
void printItemsTable() {
    cout << BOLD << YELLOW << "\n  ┌─────────────────────────────────────────────────┐\n";
    cout << "  │           📦  DAFTAR ITEM TERSEDIA              │\n";
    cout << "  ├────────┬──────────┬──────────┬───────────────┤\n";
    cout << "  │  Item  │  Berat   │  Nilai   │  Rasio (V/W)  │\n";
    cout << "  ├────────┼──────────┼──────────┼───────────────┤\n";
    cout << RESET;
    for (auto& it : items) {
        cout << "  │  " << CYAN << "  " << setw(2) << it.id << "  " << RESET;
        cout << "│  " << WHITE << setw(6) << it.weight << "  " << RESET;
        cout << "│  " << GREEN << setw(6) << it.value << "  " << RESET;
        cout << "│  " << ORANGE << setw(11) << fixed << setprecision(3) << it.ratio << "  " << RESET << "│\n";
    }
    cout << BOLD << YELLOW;
    cout << "  └────────┴──────────┴──────────┴───────────────┘\n";
    cout << "  " << DIM << WHITE << "  Kapasitas Knapsack: " << BOLD << CYAN << capacity << RESET << "\n\n";
}

// ─── Calculate Upper Bound (Fractional Knapsack Relaxation) ──────────────
double calculateBound(Node& node, int n) {
    if (node.weight >= capacity) return 0;

    double bound = node.value;
    int totalWeight = node.weight;
    int j = node.level + 1;

    while (j <= n && totalWeight + items[j-1].weight <= capacity) {
        totalWeight += items[j-1].weight;
        bound += items[j-1].value;
        j++;
    }

    if (j <= n) {
        bound += (double)(capacity - totalWeight) * items[j-1].ratio;
    }

    return bound;
}

// ─── Print Node Box ───────────────────────────────────────────────────────
void printNodeBox(TreeNode& tn, bool isOptimal) {
    string color = isOptimal ? GREEN : (tn.pruned ? RED : CYAN);
    string label = tn.decision == 'R' ? "ROOT" :
                   (tn.decision == 'Y' ? "✓ Ambil" : "✗ Skip");
    string status = tn.pruned ? "[PRUNED]" : (isOptimal ? "[OPTIMAL]" : "");

    cout << color << BOLD << "[" << tn.id << "] " << label << RESET;
    cout << " W:" << YELLOW << tn.weight << RESET;
    cout << " V:" << GREEN << tn.value << RESET;
    cout << " B:" << MAGENTA << fixed << setprecision(1) << tn.bound << RESET;
    if (!status.empty()) cout << " " << (isOptimal ? GREEN : RED) << status << RESET;
}

// ─── Compact Tree Visualization ─────────────────────────────────────────
void printTree() {
    cout << "\n" << BOLD << CYAN;
    printLine('═', 70, CYAN);
    cout << "║" << centerText("🌳  POHON PENCARIAN BRANCH AND BOUND", 68) << "║\n";
    printLine('═', 70, CYAN);
    cout << RESET << "\n";

    // Group nodes by level
    int maxLevel = 0;
    for (auto& tn : tree) maxLevel = max(maxLevel, tn.level);

    // Print level by level
    for (int lvl = 0; lvl <= maxLevel; lvl++) {
        cout << BOLD << BLUE << "  Level " << lvl;
        if (lvl == 0) cout << " (Root)";
        else cout << " (Item " << lvl << ": " << CYAN << items[lvl-1].id << RESET << BLUE
                  << " W=" << items[lvl-1].weight << " V=" << items[lvl-1].value << ")";
        cout << RESET << "\n";
        cout << "  " << DIM << WHITE;
        printLine('·', 66, DIM);
        cout << RESET;

        vector<TreeNode*> levelNodes;
        for (auto& tn : tree)
            if (tn.level == lvl) levelNodes.push_back(&tn);

        for (auto* tn : levelNodes) {
            // Print indent with tree structure
            cout << "  ";
            for (int i = 0; i < lvl; i++) cout << "│  ";
            if (lvl > 0) {
                cout << (tn->decision == 'Y' ? "├─Y " : "└─N ");
            }

            bool isOptimal = tn->optimal;
            printNodeBox(*tn, isOptimal);
            cout << "\n";
        }
        cout << "\n";
    }
}

// ─── Main Branch and Bound ────────────────────────────────────────────────
void branchAndBound() {
    int n = items.size();

    // Sort items by value/weight ratio (descending)
    sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.ratio > b.ratio;
    });

    // Create root node
    Node root;
    root.level = 0;
    root.weight = 0;
    root.value = 0;
    root.taken = {};
    root.nodeId = nodeCounter++;
    root.parentId = -1;
    root.isPruned = false;
    root.isSolution = false;
    root.decision = 'R';
    root.bound = calculateBound(root, n);

    // Add to tree
    TreeNode rootTree;
    rootTree.id = root.nodeId;
    rootTree.parentId = -1;
    rootTree.level = 0;
    rootTree.weight = 0;
    rootTree.value = 0;
    rootTree.bound = root.bound;
    rootTree.pruned = false;
    rootTree.optimal = false;
    rootTree.decision = 'R';
    tree.push_back(rootTree);

    queue<Node> Q;
    Q.push(root);

    cout << "\n" << BOLD << CYAN;
    printLine('═', 70, CYAN);
    cout << "║" << centerText("⚙️   PROSES EKSPLORASI NODE", 68) << "║\n";
    printLine('═', 70, CYAN);
    cout << RESET;

    int stepNum = 1;

    while (!Q.empty()) {
        Node curr = Q.front(); Q.pop();

        if (curr.level == n) {
            exploredCount++;
            if (curr.value > bestValue) {
                bestValue = curr.value;
                bestItems = curr.taken;
                // Mark as solution in tree
                for (auto& tn : tree)
                    if (tn.id == curr.nodeId) tn.optimal = true;
            }
            continue;
        }

        if (curr.bound <= bestValue) {
            prunedCount++;
            for (auto& tn : tree)
                if (tn.id == curr.nodeId) tn.pruned = true;
            continue;
        }

        int nextLevel = curr.level + 1;
        Item& item = items[nextLevel - 1];

        // ── Print step info ─────────────────────────────────────────────
        cout << "\n  " << BOLD << WHITE << "Step " << stepNum++ << RESET;
        cout << " │ " << CYAN << "Node #" << curr.nodeId << RESET;
        cout << " │ Level " << curr.level << " → " << nextLevel;
        cout << " │ Item: " << ORANGE << item.id << RESET;
        cout << " (W=" << item.weight << ", V=" << item.value << ")\n";
        cout << "  " << DIM << "Best so far: V=" << GREEN << bestValue << RESET << DIM
             << "  │  Bound: " << MAGENTA << fixed << setprecision(2) << curr.bound << RESET << "\n";
        printLine('─', 60, DIM);

        // ─────────── Branch 1: AMBIL item ────────────────────────────
        if (curr.weight + item.weight <= capacity) {
            Node take = curr;
            take.level = nextLevel;
            take.weight += item.weight;
            take.value  += item.value;
            take.taken.push_back(item.id);
            take.nodeId = nodeCounter++;
            take.parentId = curr.nodeId;
            take.decision = 'Y';
            take.bound = calculateBound(take, n);

            TreeNode tnTake;
            tnTake.id = take.nodeId;
            tnTake.parentId = curr.nodeId;
            tnTake.level = nextLevel;
            tnTake.weight = take.weight;
            tnTake.value = take.value;
            tnTake.bound = take.bound;
            tnTake.pruned = false;
            tnTake.optimal = false;
            tnTake.decision = 'Y';
            tree.push_back(tnTake);

            // Update parent's children
            for (auto& tn : tree)
                if (tn.id == curr.nodeId) tn.children.push_back(take.nodeId);

            cout << "  " << GREEN << "  ✓ AMBIL" << RESET << " Item " << item.id
                 << " → W=" << take.weight << " V=" << take.value
                 << " Bound=" << MAGENTA << fixed << setprecision(2) << take.bound << RESET;

            if (take.bound > bestValue) {
                Q.push(take);
                cout << GREEN << " → Masuk Queue\n" << RESET;
            } else {
                prunedCount++;
                tree.back().pruned = true;
                cout << RED << " → PRUNED (bound ≤ best)\n" << RESET;
            }
        } else {
            cout << "  " << RED << "  ✗ SKIP" << RESET << " Item " << item.id
                 << " (terlalu berat: " << curr.weight + item.weight << " > " << capacity << ")\n";

            // Still create node to show in tree
            Node skip = curr;
            skip.level = nextLevel;
            skip.nodeId = nodeCounter++;
            skip.parentId = curr.nodeId;
            skip.decision = 'Y';
            skip.bound = -1;
            TreeNode tnSkip;
            tnSkip.id = skip.nodeId; tnSkip.parentId = curr.nodeId;
            tnSkip.level = nextLevel; tnSkip.weight = curr.weight + item.weight;
            tnSkip.value = curr.value; tnSkip.bound = -1;
            tnSkip.pruned = true; tnSkip.optimal = false; tnSkip.decision = 'Y';
            tree.push_back(tnSkip);
            for (auto& tn : tree) if (tn.id == curr.nodeId) tn.children.push_back(skip.nodeId);
        }

        // ─────────── Branch 2: TIDAK AMBIL item ──────────────────────
        {
            Node notTake = curr;
            notTake.level = nextLevel;
            notTake.nodeId = nodeCounter++;
            notTake.parentId = curr.nodeId;
            notTake.decision = 'N';
            notTake.bound = calculateBound(notTake, n);

            TreeNode tnNoTake;
            tnNoTake.id = notTake.nodeId;
            tnNoTake.parentId = curr.nodeId;
            tnNoTake.level = nextLevel;
            tnNoTake.weight = notTake.weight;
            tnNoTake.value = notTake.value;
            tnNoTake.bound = notTake.bound;
            tnNoTake.pruned = false;
            tnNoTake.optimal = false;
            tnNoTake.decision = 'N';
            tree.push_back(tnNoTake);

            for (auto& tn : tree)
                if (tn.id == curr.nodeId) tn.children.push_back(notTake.nodeId);

            cout << "  " << YELLOW << "  ○ SKIP" << RESET << " Item " << item.id
                 << " → W=" << notTake.weight << " V=" << notTake.value
                 << " Bound=" << MAGENTA << fixed << setprecision(2) << notTake.bound << RESET;

            if (notTake.bound > bestValue) {
                Q.push(notTake);
                cout << GREEN << " → Masuk Queue\n" << RESET;
            } else {
                prunedCount++;
                tree.back().pruned = true;
                cout << RED << " → PRUNED (bound ≤ best)\n" << RESET;
            }
        }

        exploredCount++;
    }
}

// ─── Print Solution ───────────────────────────────────────────────────────
void printSolution() {
    cout << "\n" << BOLD << GREEN;
    printLine('═', 70, GREEN);
    cout << "║" << centerText("🏆  SOLUSI OPTIMAL DITEMUKAN", 68) << "║\n";
    printLine('═', 70, GREEN);
    cout << RESET;

    int totalWeight = 0, totalValue = 0;
    vector<bool> selected(items.size(), false);

    for (int id : bestItems) {
        for (int i = 0; i < (int)items.size(); i++) {
            if (items[i].id == id) selected[i] = true;
        }
    }

    cout << "\n  " << BOLD << WHITE << "Item yang Dipilih:\n\n" << RESET;
    cout << "  ┌────────┬──────────┬──────────┬─────────┐\n";
    cout << "  │  Item  │  Berat   │  Nilai   │ Status  │\n";
    cout << "  ├────────┼──────────┼──────────┼─────────┤\n";

    for (int i = 0; i < (int)items.size(); i++) {
        cout << "  │  " << setw(4) << items[i].id << "  │  "
             << setw(6) << items[i].weight << "  │  "
             << setw(6) << items[i].value  << "  │  ";
        if (selected[i]) {
            cout << GREEN << " ✓ YA  " << RESET;
            totalWeight += items[i].weight;
            totalValue  += items[i].value;
        } else {
            cout << RED << " ✗ TIDAK" << RESET;
        }
        cout << "│\n";
    }
    cout << "  └────────┴──────────┴──────────┴─────────┘\n\n";

    // Summary box
    cout << "  " << BOLD << CYAN << "┌─────────────────────────────────────────┐\n";
    cout << "  │           RINGKASAN HASIL               │\n";
    cout << "  ├─────────────────────────────────────────┤\n";
    cout << "  │  Total Berat  : " << YELLOW << setw(6) << totalWeight << RESET << CYAN
         << " / " << capacity << " (kapasitas)       │\n";
    cout << "  │  Total Nilai  : " << GREEN << setw(6) << totalValue << RESET << CYAN
         << "                         │\n";
    cout << "  │  Node Dieksplorasi : " << WHITE << setw(4) << exploredCount << RESET << CYAN
         << "                     │\n";
    cout << "  │  Node Di-prune     : " << RED << setw(4) << prunedCount << RESET << CYAN
         << "                     │\n";
    cout << "  └─────────────────────────────────────────┘\n" << RESET;
}

// ─── Print Legend ─────────────────────────────────────────────────────────
void printLegend() {
    cout << "\n  " << BOLD << WHITE << "LEGENDA:\n" << RESET;
    cout << "  " << GREEN << "  ✓ Ambil" << RESET << "  = Cabang item diambil\n";
    cout << "  " << YELLOW << "  ○ Skip " << RESET << "  = Cabang item tidak diambil\n";
    cout << "  " << RED   << "  [PRUNED]  " << RESET << "= Node dipangkas (bound ≤ nilai terbaik)\n";
    cout << "  " << GREEN << "  [OPTIMAL] " << RESET << "= Solusi terbaik\n";
    cout << "  " << MAGENTA << "  B=" << RESET << "        = Upper Bound (relaksasi fraksional)\n";
    cout << "  " << YELLOW << "  W=" << RESET << "        = Berat kumulatif\n";
    cout << "  " << GREEN  << "  V=" << RESET << "        = Nilai kumulatif\n\n";
}

// ─── Input ────────────────────────────────────────────────────────────────
void inputData() {
    printBanner();

    cout << BOLD << YELLOW << "  ╔════════════════════════════════════╗\n";
    cout << "  ║       INPUT DATA KNAPSACK          ║\n";
    cout << "  ╚════════════════════════════════════╝\n" << RESET;

    int n;
    cout << "\n  " << CYAN << "Masukkan jumlah item: " << RESET;
    cin >> n;

    cout << "  " << CYAN << "Masukkan kapasitas knapsack: " << RESET;
    cin >> capacity;

    cout << "\n  " << BOLD << WHITE << "Masukkan berat dan nilai setiap item:\n" << RESET;
    for (int i = 0; i < n; i++) {
        Item it;
        it.id = i + 1;
        cout << "  " << CYAN << "Item " << setw(2) << (i+1) << RESET
             << " → Berat: ";
        cin >> it.weight;
        cout << "         → Nilai: ";
        cin >> it.value;
        it.ratio = (it.weight > 0) ? (double)it.value / it.weight : 0.0;
        items.push_back(it);
    }
}

// ─── Gantt/Progress Bar ───────────────────────────────────────────────────
void printProgressBar(string label, int value, int max, int width = 30) {
    int filled = (max > 0) ? (int)((double)value / max * width) : 0;
    cout << "  " << setw(18) << left << label << " [";
    for (int i = 0; i < width; i++) {
        if (i < filled) cout << GREEN << "█" << RESET;
        else            cout << DIM << "░" << RESET;
    }
    cout << "] " << BOLD << value << "/" << max << RESET << "\n";
}

// ─── Stats Visualization ─────────────────────────────────────────────────
void printStats() {
    cout << "\n" << BOLD << BLUE;
    printLine('═', 70, BLUE);
    cout << "║" << centerText("📊  STATISTIK PENCARIAN", 68) << "║\n";
    printLine('═', 70, BLUE);
    cout << RESET << "\n";

    int totalNodes = exploredCount + prunedCount;
    printProgressBar("Node Dieksplorasi", exploredCount, totalNodes);
    printProgressBar("Node Di-prune", prunedCount, totalNodes);
    printProgressBar("Kapasitas Terpakai",
        [&](){
            int w = 0;
            for (int id : bestItems)
                for (auto& it : items) if (it.id == id) w += it.weight;
            return w;
        }(), capacity);

    double efficiency = (totalNodes > 0) ? (double)prunedCount / totalNodes * 100 : 0;
    cout << "\n  " << BOLD << WHITE << "Efisiensi Pruning: "
         << CYAN << fixed << setprecision(1) << efficiency << "%" << RESET
         << " (semakin tinggi = semakin efisien)\n";
}

// ─── MAIN ─────────────────────────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);

    inputData();

    cout << "\n";
    printItemsTable();

    cout << BOLD << WHITE << "\n  Memulai Branch and Bound...\n" << RESET;

    branchAndBound();

    printTree();
    printSolution();
    printStats();
    printLegend();

    cout << BOLD << CYAN;
    printLine('═', 70, CYAN);
    cout << "║" << centerText("✅  Selesai. Terima kasih!", 68) << "║\n";
    printLine('═', 70, CYAN);
    cout << RESET << "\n";

    return 0;
}