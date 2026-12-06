class BSTIterator {
public:
    // Approach: Using Stack (O(h) Space)
    // 1. Maintain a stack to store the nodes.
    // 2. Initially, push all left nodes starting from the root.
    // 3. next():
    // - Pop the top node and return its value.
    // - Move to its right child.
    // - Push all left nodes of the right subtree into the stack.
    // 4. hasNext(): If the stack is not empty, return true; otherwise, return false.
    // Key idea: We simulate inorder traversal using a stack, but process nodes one by one instead of traversing the entire tree at once.

    // very important question to understand the new concept of finding the inorder traversal using stack
    stack<TreeNode*> st;

    void storeLeft(TreeNode* root) {
        if(root == NULL) return;
        while(root != NULL) {
            st.push(root);
            root = root -> left;
        }
    }

    BSTIterator(TreeNode* root) {
        storeLeft(root);
    }
    
    int next() {
        auto ans = st.top();
        st.pop();
        if(ans -> right != NULL) storeLeft(ans -> right);
        return ans -> val;
    }
    
    bool hasNext() {
        return st.size() > 0;
    }
};