# AVL Tree Insertion & Self-Balancing Implementation

This repository demonstrates AVL Tree insertion, balance factor calculation, imbalance detection and automatic rebalancing using rotations.

---

## 1. Step-by-Step Tree Construction & Insertion Trace

### Phase A: Initial AVL Tree (`40, 30, 50, 20, 60, 35, 45, 46, 41, 70`)
Inserting these elements in order produces a balanced AVL tree with **40** as the root (no rotations are triggered during this phase):

```text
          40 (BF = -1)
        /             \
    30 (BF = 0)      50 (BF = 0)
    /        \       /         \
  20         35    45 (BF = 0)  60 (BF = -1)
                  /      \            \
                41        46           70
```

### Phase B: Inserting `44`
1. **Standard BST Insertion:** `44` is placed as the right child of `41`.
2. **Imbalance Detection:** Walking back up the ancestor path:
   - `41`: BF = `-1` (Balanced)
   - `45`: BF = `+1` (Balanced)
   - `50`: BF = `+1` (Balanced)
   - `40`: Left height = `2`, Right height = `4` $\rightarrow$ **BF = `-2` (Unbalanced)**
3. **Rotation Case:** Since `40` is right-heavy (`BF = -2`) and `44 < 50` (inserted into the left subtree of the right child), this is a **Right-Left (RL) Imbalance**.
4. **Rebalancing:**
   - **Step 1 (Right Rotate at `50`):** `45` moves up to replace `50`; `46` becomes the left child of `50`.
   - **Step 2 (Left Rotate at `40`):** `45` becomes the new root of the tree; `40` becomes the left child of `45`, and `41` (with `44`) becomes the right child of `40`.

### Final Balanced AVL Tree
```text
             45 (BF = 0)
           /             \
      40 (BF = 0)       50 (BF = -1)
      /        \        /          \
  30 (BF=0)   41 (BF=-1) 46        60 (BF = -1)
   /    \         \                  \
 20      35        44                 70
```

---

## 2. How to Run
```bash
g++ -std=c++11 src/AVLtree.cpp -o avl./avl
```

The program produces inorder traversal before inserting `44`: `20 30 35 40 41 45 46 50 60 70`, sfter inserting `44`: `20 30 35 40 41 44 45 46 50 60 70` and the final AVL tree.
