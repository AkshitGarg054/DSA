class Node {
public:
    int k, v, freq;
    Node* prev;
    Node* next;

    Node(int k, int v) {
        this->k = k;
        this->v = v;
        freq = 1; // Every new node starts with frequency 1
        prev = NULL;
        next = NULL;
    }
};

// Each frequency will have its own doubly linked list.
class DLL {
public:
    Node* head = new Node(-1, -1);
    Node* tail = new Node(-1, -1);
    int sz = 0;

    DLL() {
        head->next = tail;
        tail->prev = head;
    }

    void deleteNode(Node* node) {
        Node* p = node->prev;
        Node* n = node->next;

        p->next = n;
        n->prev = p;
        sz--;
    }

    void insertAtHead(Node* node) {
        Node* n = head->next;

        head->next = node;
        node->prev = head;
        node->next = n;
        n->prev = node;
        sz++;
    }

    Node* removeLRU() {
        if (sz == 0) return NULL;

        Node* target = tail->prev;
        deleteNode(target);
        return target;
    }
};

class LFUCache {
public:
    unordered_map<int, Node*> mp;
    unordered_map<int, DLL*> freqMap;

    int sz;
    int minFreq;

    LFUCache(int capacity) {
        sz = capacity;
        minFreq = 0;
    }

    // Increase frequency and move node to the corresponding DLL.
    void updateFreq(Node* node) {
        int f = node->freq;

        DLL* oldList = freqMap[f];
        oldList->deleteNode(node);

        // If the minimum frequency list becomes empty,
        // increase minFreq.
        if (oldList->sz == 0) {
            freqMap.erase(f);

            if (minFreq == f) {
                minFreq++;
            }

            delete oldList;
        }

        node->freq++;

        // Create the new frequency list if it doesn't exist.
        if (!freqMap.count(node->freq)) {
            freqMap[node->freq] = new DLL();
        }

        // Insert at head (most recently used).
        freqMap[node->freq]->insertAtHead(node);
    }

    int get(int key) {
        if (!mp.count(key)) return -1;

        Node* node = mp[key];

        int ans = node->v;

        updateFreq(node);

        return ans;
    }

    void put(int key, int value) {
        if (sz == 0) return;

        // If key already exists, update value and frequency.
        if (mp.count(key)) {
            Node* node = mp[key];

            node->v = value;
            updateFreq(node);

            return;
        }

        // If cache is full, remove LFU node.
        if (mp.size() >= sz) {
            DLL* list = freqMap[minFreq];

            // Remove LRU node from the minimum frequency list.
            Node* target = list->removeLRU();

            mp.erase(target->k);

            if (list->sz == 0) {
                freqMap.erase(minFreq);
                delete list;
            }

            delete target;
        }

        // Insert new node with frequency 1.
        Node* newNode = new Node(key, value);

        if (!freqMap.count(1)) {
            freqMap[1] = new DLL();
        }

        freqMap[1]->insertAtHead(newNode);

        mp[key] = newNode;

        // Every new node starts with frequency 1.
        minFreq = 1;
    }
};
