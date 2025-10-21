/* POTOROACA Alexis - 315 CC */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Node {
    int frequency;
    int id;
    char name[16];
    struct Node *left, *right;
} Node;

typedef struct MinHeap {
    Node** array;
    int capacity;
    int size;
} MinHeap;


void swap(Node** a, Node** b) {
    Node* temp = *a;
    *a = *b;
    *b = temp;
}

void freeTree(Node *node) {
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    free(node);
}

void freeHeap(MinHeap* heap) {
    free(heap->array);
    free(heap);
}

Node* createNode(int frequency, const char* name, int id) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->frequency = frequency;
    node->id = id;
    strcpy(node->name, name);
    node->left = node->right = NULL;
    return node;
}

void generateVirtualName(Node *node, char *buffer) {
    if (!node) {
        buffer[0] = '\0';
        return;
    }
    if (!node->left && !node->right) {
        strcpy(buffer, node->name);
        return;
    }
    char leftName[256] = "";
    char rightName[256] = "";
    generateVirtualName(node->left, leftName);
    generateVirtualName(node->right, rightName);
    
    if (node->left->frequency < node->right->frequency) {
        strcpy(buffer, leftName);
        strcat(buffer, rightName);
    } else if (node->left->frequency > node->right->frequency) {
        strcpy(buffer, rightName);
        strcat(buffer, leftName);
    } else {
        if (strcmp(leftName, rightName) <= 0) {
            strcpy(buffer, leftName);
            strcat(buffer, rightName);
        } else {
            strcpy(buffer, rightName);
            strcat(buffer, leftName);
        }
    }
}

int compareNodes(const void* a, const void* b) {
    Node* nodeA = *(Node**)a;
    Node* nodeB = *(Node**)b;

    if (nodeA->frequency != nodeB->frequency) {
        return nodeA->frequency - nodeB->frequency;
    }
    char nameA[256], nameB[256];
    generateVirtualName(nodeA, nameA);
    generateVirtualName(nodeB, nameB);
    return strcmp(nameA, nameB);
}

MinHeap* createMinHeap(int capacity) {
    MinHeap* heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->array = (Node**)malloc(sizeof(Node*) * capacity);
    heap->capacity = capacity;
    heap->size = 0;
    return heap;
}

void heapifyUp(MinHeap* heap, int idx) {
    if (idx == 0) return;
    int parent = (idx - 1) / 2;
    if (compareNodes(&heap->array[idx], &heap->array[parent]) < 0) {
        swap(&heap->array[idx], &heap->array[parent]);
        heapifyUp(heap, parent);
    }
}

void heapifyDown(MinHeap* heap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < heap->size &&
        compareNodes(&heap->array[left], &heap->array[smallest]) < 0)
        smallest = left;
    if (right < heap->size &&
        compareNodes(&heap->array[right], &heap->array[smallest]) < 0)
        smallest = right;

    if (smallest != idx) {
        swap(&heap->array[idx], &heap->array[smallest]);
        heapifyDown(heap, smallest);
    }
}

void insertHeap(MinHeap* heap, Node* node) {
    if (heap->size == heap->capacity) {
        heap->capacity *= 2;
        heap->array = realloc(heap->array, sizeof(Node*) * heap->capacity);
    }
    heap->array[heap->size] = node;
    heapifyUp(heap, heap->size);
    heap->size++;
}

Node* extractMin(MinHeap* heap) {
    if (heap->size == 0) return NULL;
    Node* minNode = heap->array[0];
    heap->array[0] = heap->array[--heap->size];
    heapifyDown(heap, 0);
    return minNode;
}

Node* buildHuffmanTree(Node* nodes[], int n) {
    MinHeap* heap = createMinHeap(n * 2);
    for (int i = 0; i < n; i++) {
        insertHeap(heap, nodes[i]);
    }

    int nextID = n;
    while (heap->size > 1) {
        Node* left = extractMin(heap);
        Node* right = extractMin(heap);

        Node* parent = createNode(left->frequency + right->frequency, "", nextID++);
        parent->left = left;
        parent->right = right;

        insertHeap(heap, parent);
    }

    Node* root = extractMin(heap);
    freeHeap(heap);
    return root;
}

int treeDepth(Node *node) {
    if (!node) return -1;
    int leftDepth = treeDepth(node->left);
    int rightDepth = treeDepth(node->right);
    if(leftDepth > rightDepth)
        return leftDepth + 1;
    else 
        return rightDepth + 1;
}

void collectLevelNodes(Node *node, int level, Node **nodes, int *count) {
    if (!node) return;
    if (level == 0) {
        nodes[*count] = node;
        (*count)++;
        return;
    }
    collectLevelNodes(node->left, level - 1, nodes, count);
    collectLevelNodes(node->right, level - 1, nodes, count);
}

void printLevel(Node *node, int level, FILE *outputFile) {
    Node* nodes[256];
    int count = 0;

    collectLevelNodes(node, level, nodes, &count);
    qsort(nodes, count, sizeof(Node*), compareNodes);

    for (int i = 0; i < count; i++) {
        char vName[256];
        generateVirtualName(nodes[i], vName);
        if (i > 0) {
            fprintf(outputFile, " ");
        }
        fprintf(outputFile, "%d-%s", nodes[i]->frequency, vName);
    }
    fprintf(outputFile, "\n");
}

void parcurgere_binara(Node *root, const char *sir, FILE *out) {
    if (root == NULL || sir == NULL) {
        return;
    }
    
    Node *current = root;
    int i;

    for(i=0; sir[i] != '\0'; i++){
        if(sir[i] == '0')
            current = current->left;
        else if(sir[i] == '1')
            current = current->right;
        else 
            continue;
    
        if (current && current->left == NULL && current->right == NULL) {
            fprintf(out, "%s ", current->name);
            current = root;
        }
    }   
    fprintf(out, "\n");
}

int getCodeForName(Node *node, const char *target, char *code, int depth) {
    if (!node) return 0;

    if (!node->left && !node->right && strcmp(node->name, target) == 0) {
        code[depth] = '\0';
        return 1;
    }

    if (node->left) {
        code[depth] = '0';
        if (getCodeForName(node->left, target, code, depth + 1))
            return 1;
    }

    if (node->right) {
        code[depth] = '1';
        if (getCodeForName(node->right, target, code, depth + 1))
            return 1;
    }

    return 0;
}

void parcurgere_binara_reversed(Node *root, int n, FILE *in, FILE *out) {
    for (int i = 0; i < n; i++) {
        char name[16];
        if (fscanf(in, "%s", name) != 1) {
            fprintf(stderr, "Eroare\n");
            return;
        }
        char code[1024];
        if (getCodeForName(root, name, code, 0)) {
            fprintf(out, "%s", code);
        } else {
            fprintf(stderr, "Eroare\n");
        }
    }
    fprintf(out, "\n");
}

Node* findLCA(Node* root, Node* a, Node* b) {
    if (!root || root == a || root == b) return root;
    Node* left = findLCA(root->left, a, b);
    Node* right = findLCA(root->right, a, b);
    if (left && right) return root;
    return left ? left : right;
}

Node* findLCAForMultiple(Node* root, Node* nodes[], int count) {
    if (count == 0) return NULL;
    Node* lca = nodes[0];
    for (int i = 1; i < count; i++) {
        lca = findLCA(root, lca, nodes[i]);
    }
    return lca;
}

Node* findNodeByName(Node* root, const char *target) {
    if (!root) return NULL;
    if (!root->left && !root->right && strcmp(root->name, target) == 0)
        return root;
    Node *left = findNodeByName(root->left, target);
    if (left) return left;
    return findNodeByName(root->right, target);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Eroare\n");
        return 1;
    }

    if (strcmp(argv[1], "-c1") != 0 && strcmp(argv[1], "-c2") != 0 && strcmp(argv[1], "-c3") != 0 && strcmp(argv[1], "-c4") != 0) {
        fprintf(stderr, "Eroare. -c1, -c2, -c3 sau -c4\n");
        return 1;
    }

    FILE *inputFile = fopen(argv[2], "r");
    if (!inputFile) {
        perror("Eroare\n");
        return 1;
    }

    FILE *outputFile = fopen(argv[3], "w");
    if (!outputFile) {
        perror("Eroare");
        fclose(inputFile);
        return 1;
    }

    int n;
    if (fscanf(inputFile, "%d", &n) != 1) {
        fprintf(stderr, "Eroare\n");
        fclose(inputFile);
        fclose(outputFile);
        return 1;
    }

    Node* nodes[n];
    for (int i = 0; i < n; i++) {
        int frequency;
        char name[16];
        if (fscanf(inputFile, "%d %s", &frequency, name) != 2) {
            fprintf(stderr, "Eroare\n");
            fclose(inputFile);
            fclose(outputFile);
            return 1;
        }
        nodes[i] = createNode(frequency, name, i);
    }

    Node* root = buildHuffmanTree(nodes, n);

    if (strcmp(argv[1], "-c1") == 0) {
        int depth = treeDepth(root);
        for (int level = 0; level <= depth; level++) {
            printLevel(root, level, outputFile);
        }
    } else if (strcmp(argv[1], "-c2") == 0) {
        int m;
        if (fscanf(inputFile, "%d", &m) != 1) {
            fprintf(stderr, "Eroare\n");
            fclose(inputFile);
            fclose(outputFile);
            return 1;
        }

        for (int i = 0; i < m; i++) {
            char binaryCode[1024];
            if (fscanf(inputFile, "%s", binaryCode) != 1) {
                fprintf(stderr, "Eroare\n");
                fclose(inputFile);
                fclose(outputFile);
                return 1;
            }
            parcurgere_binara(root, binaryCode, outputFile);
        }
    } else if (strcmp(argv[1], "-c3") == 0) {
        int m;
        if (fscanf(inputFile, "%d", &m) != 1) {
            fprintf(stderr, "Eroare\n");
            fclose(inputFile);
            fclose(outputFile);
            return 1;
        }
        parcurgere_binara_reversed(root, m, inputFile, outputFile);
    } else if (strcmp(argv[1], "-c4") == 0) {
        int m;
        if (fscanf(inputFile, "%d", &m) != 1) {
            fprintf(stderr, "Eroare\n");
            fclose(inputFile);
            fclose(outputFile);
            return 1;
        }

        Node* errorNodes[m];
        for (int i = 0; i < m; i++) {
            char name[16];
            if (fscanf(inputFile, "%s", name) != 1) {
                fprintf(stderr, "Eroare\n");
                fclose(inputFile);
                fclose(outputFile);
                return 1;
            }
            Node* node = findNodeByName(root, name);
            if (!node) {
                fprintf(stderr, "Eroare\n");
                fclose(inputFile);
                fclose(outputFile);
                return 1;
            }
            errorNodes[i] = node;
        }

        Node* lca = findLCAForMultiple(root, errorNodes, m);
        if (lca) {
            char result[256];
            generateVirtualName(lca, result);
            fprintf(outputFile, "%s\n", result);
        }
    }

    freeTree(root);
    fclose(inputFile);
    fclose(outputFile);
    return 0;
}
