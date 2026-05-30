/**
 * ============================================================================
 * TREE TRAVERSALS IN C - A Complete Guide for CS Students
 * ============================================================================
 *
 * A Binary Tree is a hierarchical data structure where each node has at most
 * two children, referred to as the left child and right child.
 *
 * Three main traversal methods:
 * 1. PREORDER  (Root -> Left -> Right)  - "Visit root BEFORE children"
 * 2. INORDER   (Left -> Root -> Right)  - "Visit root IN-BETWEEN children"
 * 3. POSTORDER (Left -> Right -> Root)  - "Visit root AFTER children"
 *
 * Example Tree Used Throughout:
 *
 *            1
 *          /   \
 *         2     3
 *        / \   / \
 *       4   5 6   7
 *
 * Preorder:  1, 2, 4, 5, 3, 6, 7  (Root first, then subtrees)
 * Inorder:   4, 2, 5, 1, 6, 3, 7  (Left subtree, root, right subtree)
 * Postorder: 4, 5, 2, 6, 7, 3, 1  (Subtrees first, then root)
 *
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>

/* ============================================================================
 * SECTION 1: DATA STRUCTURE DEFINITION
 * ============================================================================
 */

/**
 * Structure representing a single node in the binary tree.
 *
 * Each node contains:
 * - data:  The integer value stored in this node
 * - left:  Pointer to the left child (NULL if no left child)
 * - right: Pointer to the right child (NULL if no right child)
 */
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

/* ============================================================================
 * SECTION 2: HELPER FUNCTIONS
 * ============================================================================
 */

/**
 * Creates a new node with the given data.
 *
 * Memory Allocation:
 * - Uses malloc() to allocate memory on the heap
 * - Returns NULL if allocation fails (important to check!)
 *
 * Initialization:
 * - Sets data to the provided value
 * - Sets both children to NULL (leaf node initially)
 *
 * @param data: The integer value to store in the node
 * @return: Pointer to the newly created node, or NULL on failure
 */
struct Node* createNode(int data) {
    // Allocate memory for a new node
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));

    // Check if memory allocation was successful
    if (newNode == NULL) {
        printf("Error: Memory allocation failed!\n");
        return NULL;
    }

    // Initialize the node
    newNode->data = data;    // Store the data
    newNode->left = NULL;    // No left child yet
    newNode->right = NULL;   // No right child yet

    return newNode;
}

/* ============================================================================
 * SECTION 3: TREE TRAVERSAL ALGORITHMS (RECURSIVE)
 * ============================================================================
 */

/**
 * ============================================================================
 * PREORDER TRAVERSAL (Root -> Left -> Right)
 * ============================================================================
 *
 * Algorithm:
 * 1. Visit the root node (process/print it)
 * 2. Recursively traverse the left subtree
 * 3. Recursively traverse the right subtree
 *
 * Memory Aid: "Pre" means root comes FIRST (before children)
 *
 * Use Cases:
 * - Creating a copy of the tree
 * - Getting prefix expression from expression tree
 * - Serializing a tree structure
 *
 * For our example tree:
 *            1
 *          /   \
 *         2     3
 *        / \   / \
 *       4   5 6   7
 *
 * Step-by-step execution:
 * 1. Visit 1 (root)           -> Output: 1
 * 2. Go left to 2, visit 2    -> Output: 1, 2
 * 3. Go left to 4, visit 4    -> Output: 1, 2, 4
 * 4. 4 has no children, backtrack to 2
 * 5. Go right to 5, visit 5   -> Output: 1, 2, 4, 5
 * 6. 5 has no children, backtrack to 1
 * 7. Go right to 3, visit 3   -> Output: 1, 2, 4, 5, 3
 * 8. Go left to 6, visit 6    -> Output: 1, 2, 4, 5, 3, 6
 * 9. Go right to 7, visit 7   -> Output: 1, 2, 4, 5, 3, 6, 7
 *
 * @param root: Pointer to the root of the tree/subtree
 */
void preorder(struct Node* root) {
    // Base case: if the node is NULL, return (nothing to process)
    if (root == NULL) {
        return;
    }

    // Step 1: VISIT the root (process it - here we print)
    printf("%d ", root->data);

    // Step 2: RECURSIVELY traverse the LEFT subtree
    preorder(root->left);

    // Step 3: RECURSIVELY traverse the RIGHT subtree
    preorder(root->right);
}

/**
 * ============================================================================
 * INORDER TRAVERSAL (Left -> Root -> Right)
 * ============================================================================
 *
 * Algorithm:
 * 1. Recursively traverse the left subtree
 * 2. Visit the root node (process/print it)
 * 3. Recursively traverse the right subtree
 *
 * Memory Aid: Root is visited "IN" between left and right children
 *
 * IMPORTANT PROPERTY:
 * For a Binary Search Tree (BST), inorder traversal gives nodes
 * in SORTED (ascending) order! This is a key property used in many algorithms.
 *
 * Use Cases:
 * - Getting sorted elements from a BST
 * - Getting infix expression from expression tree
 * - Validating if a tree is a valid BST
 *
 * For our example tree:
 *            1
 *          /   \
 *         2     3
 *        / \   / \
 *       4   5 6   7
 *
 * Step-by-step execution:
 * 1. Start at 1, go left to 2
 * 2. At 2, go left to 4
 * 3. At 4, go left (NULL), visit 4  -> Output: 4
 * 4. At 4, go right (NULL), backtrack to 2
 * 5. Visit 2                         -> Output: 4, 2
 * 6. At 2, go right to 5
 * 7. At 5, go left (NULL), visit 5   -> Output: 4, 2, 5
 * 8. At 5, go right (NULL), backtrack to 1
 * 9. Visit 1                         -> Output: 4, 2, 5, 1
 * 10. At 1, go right to 3
 * 11. At 3, go left to 6
 * 12. At 6, visit 6                  -> Output: 4, 2, 5, 1, 6
 * 13. Backtrack, visit 3             -> Output: 4, 2, 5, 1, 6, 3
 * 14. At 3, go right to 7, visit 7   -> Output: 4, 2, 5, 1, 6, 3, 7
 *
 * @param root: Pointer to the root of the tree/subtree
 */
void inorder(struct Node* root) {
    // Base case: if the node is NULL, return
    if (root == NULL) {
        return;
    }

    // Step 1: RECURSIVELY traverse the LEFT subtree first
    inorder(root->left);

    // Step 2: VISIT the root (process it - here we print)
    printf("%d ", root->data);

    // Step 3: RECURSIVELY traverse the RIGHT subtree
    inorder(root->right);
}

/**
 * ============================================================================
 * POSTORDER TRAVERSAL (Left -> Right -> Root)
 * ============================================================================
 *
 * Algorithm:
 * 1. Recursively traverse the left subtree
 * 2. Recursively traverse the right subtree
 * 3. Visit the root node (process/print it)
 *
 * Memory Aid: "Post" means root comes LAST (after children)
 *
 * Use Cases:
 * - Deleting a tree (delete children before parent!)
 * - Getting postfix expression from expression tree
 * - Computing size or height (need children's info first)
 * - Evaluating postfix expressions
 *
 * For our example tree:
 *            1
 *          /   \
 *         2     3
 *        / \   / \
 *       4   5 6   7
 *
 * Step-by-step execution:
 * 1. Start at 1, go left to 2
 * 2. At 2, go left to 4
 * 3. At 4, go left (NULL), go right (NULL)
 * 4. Visit 4                         -> Output: 4
 * 5. Backtrack to 2, go right to 5
 * 6. At 5, go left (NULL), go right (NULL)
 * 7. Visit 5                         -> Output: 4, 5
 * 8. Backtrack to 2, visit 2         -> Output: 4, 5, 2
 * 9. Backtrack to 1, go right to 3
 * 10. At 3, go left to 6
 * 11. Visit 6                        -> Output: 4, 5, 2, 6
 * 12. At 3, go right to 7
 * 13. Visit 7                        -> Output: 4, 5, 2, 6, 7
 * 14. Visit 3                        -> Output: 4, 5, 2, 6, 7, 3
 * 15. Visit 1                        -> Output: 4, 5, 2, 6, 7, 3, 1
 *
 * @param root: Pointer to the root of the tree/subtree
 */
void postorder(struct Node* root) {
    // Base case: if the node is NULL, return
    if (root == NULL) {
        return;
    }

    // Step 1: RECURSIVELY traverse the LEFT subtree first
    postorder(root->left);

    // Step 2: RECURSIVELY traverse the RIGHT subtree
    postorder(root->right);

    // Step 3: VISIT the root LAST (process it - here we print)
    printf("%d ", root->data);
}

/* ============================================================================
 * SECTION 4: ITERATIVE TRAVERSALS (Using Stack)
 * ============================================================================
 *
 * Why iterative versions?
 * - Recursive calls use system stack (can cause stack overflow for deep trees)
 * - Iterative versions give you explicit control over the stack
 * - Better for very deep trees
 * - Understanding iterative versions deepens understanding of recursion
 */

// Stack structure for iterative traversals
#define MAX_STACK_SIZE 100

struct Stack {
    struct Node* items[MAX_STACK_SIZE];
    int top;
};

// Initialize stack
void initStack(struct Stack* stack) {
    stack->top = -1;  // -1 indicates empty stack
}

// Check if stack is empty
int isEmpty(struct Stack* stack) {
    return stack->top == -1;
}

// Check if stack is full
int isFull(struct Stack* stack) {
    return stack->top == MAX_STACK_SIZE - 1;
}

// Push a node onto the stack
void push(struct Stack* stack, struct Node* node) {
    if (isFull(stack)) {
        printf("Stack overflow!\n");
        return;
    }
    stack->items[++stack->top] = node;
}

// Pop a node from the stack
struct Node* pop(struct Stack* stack) {
    if (isEmpty(stack)) {
        return NULL;
    }
    return stack->items[stack->top--];
}

// Peek at the top of the stack without removing
struct Node* peek(struct Stack* stack) {
    if (isEmpty(stack)) {
        return NULL;
    }
    return stack->items[stack->top];
}

/**
 * ITERATIVE PREORDER TRAVERSAL
 *
 * Uses a stack to simulate the recursive call stack.
 *
 * Algorithm:
 * 1. Push root to stack
 * 2. While stack is not empty:
 *    a. Pop a node and visit it
 *    b. Push RIGHT child first (so left is processed first)
 *    c. Push LEFT child
 */
void preorderIterative(struct Node* root) {
    if (root == NULL) return;

    struct Stack stack;
    initStack(&stack);

    // Start with the root
    push(&stack, root);

    printf("Iterative Preorder: ");

    while (!isEmpty(&stack)) {
        // Pop and visit the current node
        struct Node* current = pop(&stack);
        printf("%d ", current->data);

        // Push right first so that left is processed first (LIFO)
        if (current->right != NULL) {
            push(&stack, current->right);
        }
        if (current->left != NULL) {
            push(&stack, current->left);
        }
    }
    printf("\n");
}

/**
 * ITERATIVE INORDER TRAVERSAL
 *
 * Algorithm:
 * 1. Start from root, push all left nodes to stack
 * 2. Pop a node, visit it
 * 3. Move to its right child and repeat step 1
 */
void inorderIterative(struct Node* root) {
    struct Stack stack;
    initStack(&stack);

    struct Node* current = root;

    printf("Iterative Inorder: ");

    while (current != NULL || !isEmpty(&stack)) {
        // Go to the leftmost node, pushing all nodes on the way
        while (current != NULL) {
            push(&stack, current);
            current = current->left;
        }

        // Current is now NULL, pop from stack
        current = pop(&stack);
        printf("%d ", current->data);

        // Move to right subtree
        current = current->right;
    }
    printf("\n");
}

/**
 * ITERATIVE POSTORDER TRAVERSAL (Using Two Stacks)
 *
 * This is trickier because we need to process children before parent.
 *
 * Algorithm:
 * 1. Push root to stack1
 * 2. While stack1 is not empty:
 *    a. Pop from stack1 and push to stack2
 *    b. Push left child to stack1
 *    c. Push right child to stack1
 * 3. Pop all from stack2 and print (this gives postorder)
 */
void postorderIterative(struct Node* root) {
    if (root == NULL) return;

    struct Stack stack1, stack2;
    initStack(&stack1);
    initStack(&stack2);

    push(&stack1, root);

    while (!isEmpty(&stack1)) {
        struct Node* current = pop(&stack1);
        push(&stack2, current);

        // Push left first, then right (so right is popped first)
        if (current->left != NULL) {
            push(&stack1, current->left);
        }
        if (current->right != NULL) {
            push(&stack1, current->right);
        }
    }

    printf("Iterative Postorder: ");
    while (!isEmpty(&stack2)) {
        printf("%d ", pop(&stack2)->data);
    }
    printf("\n");
}

/* ============================================================================
 * SECTION 5: LEVEL ORDER TRAVERSAL (Bonus - BFS)
 * ============================================================================
 *
 * Also known as Breadth-First Search (BFS)
 * Visits nodes level by level, from left to right
 *
 * For our tree:
 *            1           <- Level 0
 *          /   \
 *         2     3        <- Level 1
 *        / \   / \
 *       4   5 6   7      <- Level 2
 *
 * Output: 1, 2, 3, 4, 5, 6, 7
 */

// Queue structure for level order traversal
struct Queue {
    struct Node* items[MAX_STACK_SIZE];
    int front, rear;
};

void initQueue(struct Queue* q) {
    q->front = 0;
    q->rear = -1;
}

int isQueueEmpty(struct Queue* q) {
    return q->rear < q->front;
}

void enqueue(struct Queue* q, struct Node* node) {
    q->items[++q->rear] = node;
}

struct Node* dequeue(struct Queue* q) {
    return q->items[q->front++];
}

void levelOrder(struct Node* root) {
    if (root == NULL) return;

    struct Queue queue;
    initQueue(&queue);

    enqueue(&queue, root);

    printf("Level Order (BFS): ");

    while (!isQueueEmpty(&queue)) {
        struct Node* current = dequeue(&queue);
        printf("%d ", current->data);

        // Add children to queue (left first, then right)
        if (current->left != NULL) {
            enqueue(&queue, current->left);
        }
        if (current->right != NULL) {
            enqueue(&queue, current->right);
        }
    }
    printf("\n");
}

/* ============================================================================
 * SECTION 6: UTILITY FUNCTIONS
 * ============================================================================
 */

/**
 * Calculate the height of the tree
 * Height = number of edges on longest path from root to leaf
 */
int height(struct Node* root) {
    if (root == NULL) {
        return -1;  // Height of empty tree is -1 (or 0, depending on convention)
    }

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    // Height is 1 + maximum of left and right subtree heights
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

/**
 * Count total number of nodes in the tree
 */
int countNodes(struct Node* root) {
    if (root == NULL) {
        return 0;
    }

    // Count = 1 (current node) + nodes in left subtree + nodes in right subtree
    return 1 + countNodes(root->left) + countNodes(root->right);
}

/**
 * Free all memory allocated for the tree
 * Uses postorder traversal (must delete children before parent!)
 */
void freeTree(struct Node* root) {
    if (root == NULL) {
        return;
    }

    // First, free left subtree
    freeTree(root->left);

    // Then, free right subtree
    freeTree(root->right);

    // Finally, free the current node
    free(root);
}

/**
 * Print tree structure (rotated 90 degrees - right subtree on top)
 */
void printTree(struct Node* root, int level) {
    if (root == NULL) {
        return;
    }

    // Print right subtree first (will appear on top)
    printTree(root->right, level + 1);

    // Print current node with indentation
    for (int i = 0; i < level; i++) {
        printf("    ");
    }
    printf("%d\n", root->data);

    // Print left subtree
    printTree(root->left, level + 1);
}

/* ============================================================================
 * SECTION 7: MAIN FUNCTION - DEMONSTRATION
 * ============================================================================
 */

int main() {
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║         BINARY TREE TRAVERSALS - DEMONSTRATION               ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n\n");

    /*
     * Constructing the following binary tree:
     *
     *            1
     *          /   \
     *         2     3
     *        / \   / \
     *       4   5 6   7
     */

    // Create nodes
    struct Node* root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);
    root->right->left = createNode(6);
    root->right->right = createNode(7);

    // Display tree structure
    printf("Tree Structure (rotated 90°, right subtree on top):\n");
    printf("─────────────────────────────────────────────────\n");
    printTree(root, 0);
    printf("\n");

    // Display tree properties
    printf("Tree Properties:\n");
    printf("─────────────────────────────────────────────────\n");
    printf("Height: %d\n", height(root));
    printf("Total Nodes: %d\n\n", countNodes(root));

    // ═══════════════════════════════════════════════════════════════
    // RECURSIVE TRAVERSALS
    // ═══════════════════════════════════════════════════════════════
    printf("╔═══════════════════════════════════════════════════════════════╗\n");
    printf("║                   RECURSIVE TRAVERSALS                        ║\n");
    printf("╚═══════════════════════════════════════════════════════════════╝\n\n");

    printf("PREORDER (Root → Left → Right):\n");
    printf("Visit root first, then recursively visit left and right subtrees\n");
    printf("Output: ");
    preorder(root);
    printf("\n\n");

    printf("INORDER (Left → Root → Right):\n");
    printf("Recursively visit left subtree, then root, then right subtree\n");
    printf("Note: For BST, this gives sorted order!\n");
    printf("Output: ");
    inorder(root);
    printf("\n\n");

    printf("POSTORDER (Left → Right → Root):\n");
    printf("Recursively visit both subtrees first, then visit root\n");
    printf("Note: Used for deleting trees (children before parent)\n");
    printf("Output: ");
    postorder(root);
    printf("\n\n");

    // ═══════════════════════════════════════════════════════════════
    // ITERATIVE TRAVERSALS
    // ═══════════════════════════════════════════════════════════════
    printf("╔═══════════════════════════════════════════════════════════════╗\n");
    printf("║                   ITERATIVE TRAVERSALS                        ║\n");
    printf("╚═══════════════════════════════════════════════════════════════╝\n\n");

    preorderIterative(root);
    inorderIterative(root);
    postorderIterative(root);
    printf("\n");

    // ═══════════════════════════════════════════════════════════════
    // LEVEL ORDER TRAVERSAL
    // ═══════════════════════════════════════════════════════════════
    printf("╔═══════════════════════════════════════════════════════════════╗\n");
    printf("║                 LEVEL ORDER TRAVERSAL (BFS)                   ║\n");
    printf("╚═══════════════════════════════════════════════════════════════╝\n\n");

    levelOrder(root);
    printf("\n");

    // ═══════════════════════════════════════════════════════════════
    // SUMMARY TABLE
    // ═══════════════════════════════════════════════════════════════
    printf("╔═══════════════════════════════════════════════════════════════╗\n");
    printf("║                        SUMMARY TABLE                          ║\n");
    printf("╚═══════════════════════════════════════════════════════════════╝\n\n");

    printf("┌────────────┬──────────────────────┬─────────────────────────┐\n");
    printf("│ Traversal  │ Order                │ Common Use Cases        │\n");
    printf("├────────────┼──────────────────────┼─────────────────────────┤\n");
    printf("│ Preorder   │ Root → Left → Right  │ Copy tree, prefix expr  │\n");
    printf("│ Inorder    │ Left → Root → Right  │ Sorted order (BST)      │\n");
    printf("│ Postorder  │ Left → Right → Root  │ Delete tree, postfix    │\n");
    printf("│ Level Order│ Level by level (BFS) │ Find shortest path      │\n");
    printf("└────────────┴──────────────────────┴─────────────────────────┘\n\n");

    // Free allocated memory
    printf("Freeing tree memory...\n");
    freeTree(root);
    printf("Done! Memory freed successfully.\n");

    return 0;
}

/* ============================================================================
 * SECTION 8: PRACTICE EXERCISES
 * ============================================================================
 *
 * Try these exercises to deepen your understanding:
 *
 * 1. EASY: Modify the tree and predict the outputs before running
 *
 * 2. MEDIUM: Implement a function that:
 *    - Finds the maximum value in the tree
 *    - Checks if a value exists in the tree
 *    - Counts leaf nodes (nodes with no children)
 *
 * 3. HARD:
 *    - Construct a tree from given preorder and inorder traversals
 *    - Implement Morris Traversal (constant space, no stack)
 *    - Convert binary tree to its mirror image
 *
 * 4. CHALLENGE:
 *    - Given preorder: [1,2,4,5,3,6,7] and inorder: [4,2,5,1,6,3,7]
 *      Can you reconstruct the tree?
 *    - Hint: First element of preorder is always root!
 *
 * ============================================================================
 * TIME & SPACE COMPLEXITY
 * ============================================================================
 *
 * All traversals:
 * - Time Complexity:  O(n) - visit each node exactly once
 * - Space Complexity:
 *   - Recursive: O(h) where h = height (due to call stack)
 *   - Iterative: O(h) for explicit stack
 *   - Level Order: O(w) where w = maximum width of tree
 *
 * For a balanced tree: h = O(log n)
 * For a skewed tree:   h = O(n)
 *
 * ============================================================================
 * COMPILATION & EXECUTION
 * ============================================================================
 *
 * To compile: gcc -o tree_traversals tree_traversals.c
 * To run:     ./tree_traversals
 *
 * ============================================================================
 */
