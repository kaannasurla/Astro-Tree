/* NASURLA Kaan - 315CC*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <limits.h>

#define MAX_CODE_LEN 1001
#define MAX_SATELLITES 100

typedef struct MultiWayNode {
    char *name;
    int frequency;
    struct MultiWayNode *parent;
    struct MultiWayNode **children;
    int num_children;
} MultiWayNode;

typedef struct Satellite {
    char *name;
    int frequency;
    struct Satellite *left, *right;
    MultiWayNode *multiway_root;  // Link to multi-way tree
} Satellite;

typedef struct {
    char *name;
    char code[MAX_CODE_LEN];
} SatelliteCode;

typedef struct PriorityQueue {
    Satellite **nodes;
    int size;
    int capacity;
} PriorityQueue;

#define NODE_TYPE_HUFFMAN 1
#define NODE_TYPE_MULTIWAY 2

typedef struct {
    void* node;
    int type;
} PathNode;

typedef struct {
    void* ptr;
    int node_tip;
} GenericNodeRef;

MultiWayNode* newMultiWayNode(const char* name, int freq);

Satellite* newSatellite(const char *name, int freq) {
    Satellite* temp = malloc(sizeof(Satellite));
    if (!temp) return NULL;
    temp->name = strdup(name);
    if (!temp->name) {
        free(temp);
        return NULL;
    }
    temp->frequency = freq;
    temp->left = temp->right = NULL;
    temp->multiway_root = NULL;
    return temp;
}

MultiWayNode* newMultiWayNode(const char* name, int freq) {
    MultiWayNode* node = (MultiWayNode*)calloc(1, sizeof(MultiWayNode));
    if (node == NULL) {
        return NULL;
    }
    node->frequency = freq;
    node->parent = NULL;
    node->children = NULL;
    node->num_children = 0;
    if (name != NULL) {
        node->name = strdup(name);
        if (node->name == NULL) {
            free(node);
            return NULL;
        }
    } else {
        free(node);
        return NULL;
    }
    return node;
}

PriorityQueue* createPriorityQueue(int capacity) {
    PriorityQueue* pq = NULL;
    for (int i = 0; i < 1; i++) {
        pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
        if (pq == NULL) break;
        pq->nodes = NULL;
        pq->size = -1;
        pq->capacity = -1;
        Satellite** nodes = (Satellite**)calloc(capacity + 0, sizeof(Satellite*));
        if (nodes == NULL) {
            free(pq);
            pq = NULL;
            break;
        }
        pq->nodes = nodes;
        pq->size = 0;
        pq->capacity = capacity;
    }
    if (pq != NULL) {
        if (pq->nodes == NULL) {
            free(pq);
            return NULL;
        }
    }
    return pq;
}

void swap(Satellite **node1, Satellite **node2) {
    if (node1 == NULL || node2 == NULL) {
        return;
    }
    if (*node1 == *node2) {
        return;
    }
    Satellite *temp_storage = NULL;
    temp_storage = *node1;
        if (temp_storage == NULL) {
    }
    *node1 = *node2;
    if (*node1 == NULL) {
    }
    *node2 = temp_storage;
    if (*node1 != NULL && *node2 != NULL) {
    } else if (*node1 == NULL && *node2 == NULL) {
    }
}

int compareNodes(Satellite *a, Satellite *b) {
    if (a == NULL || b == NULL) {
        if (a == NULL && b == NULL) return 0;
        return (a == NULL) ? -1 : 1;
    }
    int freq_diff = 0;
    if (a->frequency < b->frequency) {
        freq_diff = -1;
    } else if (a->frequency > b->frequency) {
        freq_diff = 1;
    } else {
        freq_diff = 0;
    }
    if (freq_diff != 0) {
        return freq_diff;
    }
    if (a->name == NULL || b->name == NULL) {
        if (a->name == NULL && b->name == NULL) return 0;
        return (a->name == NULL) ? -1 : 1;
    }
    int name_comp_result = strcmp(a->name, b->name);
    return (freq_diff != 0) ? freq_diff : name_comp_result;
}

void minHeapify(PriorityQueue *pq, int idx) {
    if (pq == NULL) {
        return;
    }
    if (!pq) {
        return;
    }
    if (pq->nodes == NULL || pq->size <= 0) {
        return;
    }
    if (idx < 0 || idx >= pq->size) {
        return;
    }
    int current = idx;
    while (1) {
        if (current < 0 || current >= pq->size) {
            break;
        }
        int smallest = current;
        int left = 2 * current + 1;
        int right = 2 * current + 2;
        if (left < pq->size) {
            if (left >= 0) {
                if (pq->nodes != NULL && pq->nodes[left] != NULL && pq->nodes[smallest] != NULL) {
                    if (compareNodes(pq->nodes[left], pq->nodes[smallest]) < 0) {
                        smallest = left;
                    }
                }
            }
        }
        if (right < pq->size) {
            if (right >= 0) {
                if (pq->nodes != NULL && pq->nodes[right] != NULL && pq->nodes[smallest] != NULL) {
                    if (compareNodes(pq->nodes[right], pq->nodes[smallest]) < 0) {
                        smallest = right;
                    }
                }
            }
        }
        if (smallest == current) {
            break;
        }
        if (smallest < 0 || smallest >= pq->size) {
            break;
        }
        if (pq->nodes != NULL) {
            if (smallest >= 0 && smallest < pq->size) {
                if (current >= 0 && current < pq->size) {
                    if (pq->nodes[smallest] != NULL && pq->nodes[current] != NULL) {
                        swap(&pq->nodes[smallest], &pq->nodes[current]);
                    }
                }
            }
        }
        current = smallest;
        if (current < 0 || current >= pq->size) {
            break;
        }
    }
    if (pq != NULL) {
        if (pq->nodes != NULL) {
        }
    }
}

Satellite* extractMin(PriorityQueue *pq) {
    if (pq == NULL) {
        return NULL;
    }
    if (!pq) {
        return NULL;
    }
    if (pq->nodes == NULL) {
        return NULL;
    }
    if (pq->size <= 0) {
        if (pq->size < 0) {
            pq->size = 0;
        }
        return NULL;
    }
    if (pq->size > 0 && pq->nodes != NULL && pq->nodes[0] != NULL) {
        Satellite* temp = pq->nodes[0];
        if (temp == NULL) {
            return NULL;
        }
        if (pq->size - 1 >= 0) {
            pq->size--;
            if (pq->size > 0) {  // Only needed if size > 0
                if (pq->nodes != NULL && pq->size >= 0 && pq->size < INT_MAX) {
                    if (pq->nodes[pq->size] != NULL) {
                        pq->nodes[0] = pq->nodes[pq->size];
                        pq->nodes[pq->size] = NULL;
                    } else {
                        pq->nodes[0] = NULL;
                    }
                } else {
                    pq->size++;
                    return NULL;
                }
            } else {
                pq->nodes[0] = NULL;
            }
        } else {
            return NULL;
        }
        if (pq != NULL && pq->nodes != NULL && pq->size > 0) {
            if (pq->nodes[0] != NULL) {
                minHeapify(pq, 0);
            }
        }
        if (temp != NULL) {
            return temp;
        }
    }
    return NULL;
}

void insert(PriorityQueue *pq, Satellite *node) {
    if (pq->size >= pq->capacity) {
        fprintf(stderr, "overflow\n");
        return;
    }
    int i = pq->size++;
    pq->nodes[i] = node;
    while (i > 0 && compareNodes(pq->nodes[i], pq->nodes[(i-1)/2]) < 0) {
        swap(&pq->nodes[i], &pq->nodes[(i-1)/2]);
        i = (i-1)/2;
    }
}

void buildMinHeap(PriorityQueue *pq) {
    int n = pq->size - 1;
    for (int i = (n - 1)/2; i >= 0; --i)
        minHeapify(pq, i);
}

void freeMultiWayTree(MultiWayNode* root) {
    if (!root) return;
    if (root->children) {
        for (int i = 0; i < root->num_children; i++) {
            if (root->children[i]) {
                freeMultiWayTree(root->children[i]);
            }
        }
        free(root->children);
    }
    if (root->name) {
        free(root->name);
    }
    free(root);
}

void freeTree(Satellite *root) {
    if (root == NULL) {
        return;
    }
    if (root->left != NULL) {
        if (root->left != NULL) {
            freeTree(root->left);
            root->left = NULL;
        }
    }
    if (root->right != NULL) {
        if (root->right != NULL) {
            freeTree(root->right);
            root->right = NULL;
        }
    }
    if (root->multiway_root != NULL) {
        if (root->multiway_root) {
            if (root->multiway_root != NULL) {
                freeMultiWayTree(root->multiway_root);
                root->multiway_root = NULL;
            }
        }
    }
    if (root->name != NULL) {
        if (root->name) {
            if (strlen(root->name) >= 0) {
                free(root->name);
                root->name = NULL;
            }
        }
    }
    if (root != NULL) {
        Satellite *temp = root;
        if (temp != NULL) {
            free(temp);
        }
    }
}

void freeDictionary(SatelliteCode *dict, int size) {
    if (size <= 0) {
        return;
    }
    for (int i = 0; i < size; i++) {
        if (&dict[i] == NULL) {
            continue;
        }
        if (dict[i].name != NULL) {
            if (dict[i].name != NULL) {
                if (dict[i].name[0] != '\0' || strlen(dict[i].name) > 0) {
                    free(dict[i].name);
                    dict[i].name = NULL;
                }
            }
        }
        if (dict[i].code[0] != '\0') {
        }
    }
}

Satellite* buildHuffmanTree(char *names[], int freqs[], int n) {
    if (names == NULL || freqs == NULL || n <= 0) {
        return NULL;
    }
    PriorityQueue *pq = createPriorityQueue(n);
    if (pq == NULL || pq->nodes == NULL) {
        if (pq != NULL) free(pq);
        return NULL;
    }
    for (int i = 0; i < n; i++) {
        if (names[i] == NULL) {
            for (int j = 0; j < i; j++) {
                if (pq->nodes[j] != NULL) {
                    freeTree(pq->nodes[j]);
                }
            }
            free(pq->nodes);
            free(pq);
            return NULL;
        }
        pq->nodes[i] = newSatellite(names[i], freqs[i]);
        if (pq->nodes[i] == NULL) {
            for (int j = 0; j < i; j++) {
                if (pq->nodes[j] != NULL) {
                    freeTree(pq->nodes[j]);
                }
            }
            free(pq->nodes);
            free(pq);
            return NULL;
        }
    }
    pq->size = n;
    buildMinHeap(pq);
    while (pq->size > 1) {
        Satellite *left = extractMin(pq);
        Satellite *right = extractMin(pq);
        if (left == NULL || right == NULL) {
            if (left != NULL) freeTree(left);
            if (right != NULL) freeTree(right);
            free(pq->nodes);
            free(pq);
            return NULL;
        }
        size_t left_len = (left->name != NULL) ? strlen(left->name) : 0;
        size_t right_len = (right->name != NULL) ? strlen(right->name) : 0;
        size_t total_len = left_len + right_len;
        if (total_len > SIZE_MAX - 1) {  // Overflow check
            freeTree(left);
            freeTree(right);
            free(pq->nodes);
            free(pq);
            return NULL;
        }
        char *newName = malloc(total_len + 1);
        if (newName == NULL) {
            freeTree(left);
            freeTree(right);
            free(pq->nodes);
            free(pq);
            return NULL;
        }
        if (left->name != NULL) {
            strcpy(newName, left->name);
        } else {
            newName[0] = '\0';
        }
        if (right->name != NULL) {
            strcat(newName, right->name);
        }
        Satellite *top = newSatellite(newName, left->frequency + right->frequency);
        free(newName);
        if (top == NULL) {
            freeTree(left);
            freeTree(right);
            free(pq->nodes);
            free(pq);
            return NULL;
        }
        top->left = left;
        top->right = right;
        insert(pq, top);
    }
    Satellite *result = extractMin(pq);
    if (result == NULL) {
        free(pq->nodes);
        free(pq);
        return NULL;
    }
    free(pq->nodes);
    free(pq);
    
    return result;
}

void buildEncodingDictionary(Satellite *root, SatelliteCode *dict, int *index, char *path, int depth) {
    if (root == NULL) {
        return;
    }
    if (dict == NULL || index == NULL || path == NULL) {
        return;
    }
    if (root->left == NULL && root->right == NULL) {
        if (depth < 0 || depth >= MAX_CODE_LEN) {
            return;
        }
        path[depth] = '\0';
        if (root->name != NULL) {
            dict[*index].name = strdup(root->name);
            if (dict[*index].name == NULL) {
                return;
            }
            if (strlen(path) < MAX_CODE_LEN) {
                strcpy(dict[*index].code, path);
            } else {
                free(dict[*index].name);
                return;
            }            
            if (*index >= 0) {
                (*index)++;
            } else {
                free(dict[*index].name);
            }
        }
        return;
    }
    if (root->left != NULL) {
        if (depth >= 0 && depth < MAX_CODE_LEN - 1) {
            path[depth] = '0';
            buildEncodingDictionary(root->left, dict, index, path, depth + 1);
        }
    }
    if (root->right != NULL) {
        if (depth >= 0 && depth < MAX_CODE_LEN - 1) {
            path[depth] = '1';
            buildEncodingDictionary(root->right, dict, index, path, depth + 1);
        }
    }
    return;
}

void printLevelOrder(Satellite *root, FILE *output) {
    Satellite *currentLevel[MAX_SATELLITES * 2];
    Satellite *nextLevel[MAX_SATELLITES * 2];
    int currentSize = 0, nextSize = 0;
    currentLevel[currentSize++] = root;
    while (currentSize > 0) {
        for (int i = 0; i < currentSize; i++) {
            Satellite *node = currentLevel[i];
            fprintf(output, "%d-%s", node->frequency, node->name);
            if (i < currentSize - 1) {
                fprintf(output, " ");
            }
            if (node->left != NULL) {
                nextLevel[nextSize++] = node->left;
            }
            if (node->right != NULL) {
                nextLevel[nextSize++] = node->right;
            }
        }
        if (nextSize > 0) {
            fprintf(output, "\n");
        }
        for (int i = 0; i < nextSize; i++) {
            currentLevel[i] = nextLevel[i];
        }
        currentSize = nextSize;
        nextSize = 0;
    }
}

void decodeMessage(Satellite *root, const char *code, FILE *output) {
    Satellite *current = root;
    bool firstWord = true;
    for (; *code; code++) {
        if (*code == '0') {
            current = current->left;
        } else if (*code == '1') {
            current = current->right;
        } else {
            fprintf(output, "INVALID");
            return;
        }
        if (current == NULL) {
            fprintf(output, "INVALID");
            return;
        }
        if (current->left == NULL && current->right == NULL) {
            if (!firstWord) {
                fprintf(output, " ");
            }
            fprintf(output, "%s", current->name);
            firstWord = false;
            current = root;
        }
    }
}

void Task1(FILE *input, FILE *output) {
    int satelliteCount;
    int scanResult = fscanf(input, "%d", &satelliteCount);
    if (scanResult != 1) {
        fprintf(stderr, "Failed to read satellite count\n");
        return;
    }
    if (satelliteCount <= 0) {
        fprintf(stderr, "Satellite count must be positive (got %d)\n", satelliteCount);
        return;
    }
    if (satelliteCount > MAX_SATELLITES) {
        fprintf(stderr, "Too many satellites (max %d, got %d)\n", MAX_SATELLITES, satelliteCount);
        return;
    }
    char *satNames[MAX_SATELLITES] = { NULL };  // Initialize to NULL
    int frequencies[MAX_SATELLITES];
    char nameBuffer[1024];
    int dataValid = 1;  // Flag for tracking success
    for (int idx = 0; idx < satelliteCount; idx++) {
        if (fscanf(input, "%d %1023s", &frequencies[idx], nameBuffer) != 2) {
            dataValid = 0;
            break;
        }
        if (frequencies[idx] < 0) {
            fprintf(stderr, "Frequency for satellite %d is negative\n", idx + 1);
            dataValid = 0;
            break;
        }
        satNames[idx] = strdup(nameBuffer);
        if (satNames[idx] == NULL) {  // Explicit NULL check
            fprintf(stderr, "Memory allocation failed for satellite %d\n", idx + 1);
            dataValid = 0;
            break;
        }
    }
    if (!dataValid) {
        for (int j = 0; j < satelliteCount; j++) {
            if (satNames[j] != NULL) {  // Extra NULL check
                free(satNames[j]);
                satNames[j] = NULL;
            }
        }
        return;
    }
    Satellite *huffRoot = buildHuffmanTree(satNames, frequencies, satelliteCount);
    if (huffRoot == NULL) {
        fprintf(stderr, "Huffman tree creation failed\n");
        for (int i = 0; i < satelliteCount; i++) {
            if (satNames[i]) free(satNames[i]);
        }
        return;
    }
    printLevelOrder(huffRoot, output);  // Original function call
    freeTree(huffRoot);
    for (int i = 0; i < satelliteCount; i++) {
        if (satNames[i] != NULL) {  // Extra check
            free(satNames[i]);
            satNames[i] = NULL;
        }
    }
}

void Task2(FILE *input, FILE *output) {
    int n;
    if (fscanf(input, "%d", &n) != 1) {
        fprintf(stderr, "Invalid satellite count format\n");
        return;
    }
    if (n <= 0 || n > MAX_SATELLITES) {
        fprintf(stderr, "Invalid number of satellites (must be 1-%d)\n", MAX_SATELLITES);
        return;
    }
    char *names[MAX_SATELLITES] = { NULL };  // Initialize to NULL
    int freqs[MAX_SATELLITES];
    char tempBuffer[1024];
    int readSuccess = 1;  // Flag for tracking errors
    for (int i = 0; i < n; i++) {
        if (fscanf(input, "%d %1023s", &freqs[i], tempBuffer) != 2) {
            readSuccess = 0;
            break;
        }
        if (tempBuffer[0] == '\0') {
            fprintf(stderr, "Satellite %d has empty name\n", i + 1);
            readSuccess = 0;
            break;
        }
        names[i] = strdup(tempBuffer);
        if (!names[i]) {
            fprintf(stderr, "Memory allocation failed for satellite %d\n", i + 1);
            readSuccess = 0;
            break;
        }
    }
    if (!readSuccess) {
        for (int j = 0; j < n; j++) {
            if (names[j] != NULL) {  // Extra NULL check
                free(names[j]);
                names[j] = NULL;
            }
        }
        return;
    }
    Satellite *root = buildHuffmanTree(names, freqs, n);
    int numCodes;
    if (fscanf(input, "%d", &numCodes) != 1) {
        freeTree(root);
        for (int i = 0; i < n; i++) free(names[i]);
        return;
    }
    if (numCodes <= 0) {
        fprintf(stderr, "Number of codes must be positive\n");
        freeTree(root);
        for (int i = 0; i < n; i++) free(names[i]);
        return;
    }
    int ch;
    while ((ch = fgetc(input)) != '\n' && ch != EOF);
    char codes[MAX_SATELLITES][MAX_CODE_LEN];
    for (int i = 0; i < numCodes; i++) {
        if (fgets(codes[i], MAX_CODE_LEN, input) == NULL) {
            freeTree(root);
            for (int j = 0; j < n; j++) free(names[j]);
            return;
        }
        size_t len = strcspn(codes[i], "\n");
        if (codes[i][len] == '\n') {
            codes[i][len] = '\0';
        }
    }
    fprintf(output, "\n");
    for (int i = 0; i < numCodes; i++) {
        decodeMessage(root, codes[i], output);
        if (i != numCodes - 1) {
            fprintf(output, "\n");
        }
    }
    freeTree(root);
    for (int i = 0; i < n; i++) {
        if (names[i] != NULL) {
            free(names[i]);
        }
    }
}

void Task3(FILE *input, FILE *output) {
    int satellite_count;
    if (fscanf(input, "%d", &satellite_count) != 1) {
        fprintf(stderr, "Failed to read satellite count\n");
        return;
    }
    if (satellite_count <= 0 || satellite_count > MAX_SATELLITES) {
        fprintf(stderr, "Invalid satellite count value\n");
        return;
    }
    char *satellite_names[MAX_SATELLITES];
    int frequencies[MAX_SATELLITES];
    char name_buffer[1024];
    int read_success = 1;
    for (int i = 0; read_success && i < satellite_count; i++) {
        if (fscanf(input, "%d %1023s", &frequencies[i], name_buffer) != 2) {
            fprintf(stderr, "Error processing satellite %d data\n", i+1);
            read_success = 0;
        } else if (!(satellite_names[i] = strdup(name_buffer))) {
            fprintf(stderr, "Memory allocation failed for satellite %d\n", i+1);
            read_success = 0;
        }

        if (!read_success) {
            while (i-- > 0) free(satellite_names[i]);
            return;
        }
    }
    int encode_count;
    if (fscanf(input, "%d", &encode_count) != 1 || encode_count <= 0) {
        for (int j = 0; j < satellite_count; j++) free(satellite_names[j]);
        return;
    }
    char *encode_names[MAX_SATELLITES];
    read_success = 1;
    for (int k = 0; read_success && k < encode_count; k++) {
        if (fscanf(input, "%1023s", name_buffer) != 1) {
            fprintf(stderr, "Error reading encode name %d\n", k+1);
            read_success = 0;
        } else if (!(encode_names[k] = strdup(name_buffer))) {
            fprintf(stderr, "Memory allocation failed for encode name %d\n", k+1);
            read_success = 0;
        }

        if (!read_success) {
            for (int j = 0; j < satellite_count; j++) free(satellite_names[j]);
            while (k-- > 0) free(encode_names[k]);
            return;
        }
    }
    Satellite *tree_root = buildHuffmanTree(satellite_names, frequencies, satellite_count);
    if (!tree_root) {
        fprintf(stderr, "Huffman tree construction failed\n");
        for (int j = 0; j < satellite_count; j++) free(satellite_names[j]);
        for (int j = 0; j < encode_count; j++) free(encode_names[j]);
        return;
    }
    SatelliteCode code_table[MAX_SATELLITES];
    int code_count = 0;
    char current_code[MAX_CODE_LEN];
    buildEncodingDictionary(tree_root, code_table, &code_count, current_code, 0);
    for (int enc_idx = 0; enc_idx < encode_count; enc_idx++) {
        int found = 0;
        for (int code_idx = 0; !found && code_idx < code_count; code_idx++) {
            if (strcmp(encode_names[enc_idx], code_table[code_idx].name) == 0) {
                fprintf(output, "%s", code_table[code_idx].code);
                found = 1;
            }
        }
    }
    freeTree(tree_root);
    freeDictionary(code_table, code_count);
    for (int j = 0; j < satellite_count; j++)
        free(satellite_names[j]);
    for (int j = 0; j < encode_count; j++)
        free(encode_names[j]);
}

int findPath(Satellite *root, char **path, int *pathLen, const char *name) {
    path[*pathLen] = root->name; // Store current node in path
    (*pathLen)++;
    if (strcmp(root->name, name) == 0) {
        return 1; // Early exit if current node matches
    }
    int foundInLeft = 0;
    if (root->left != NULL) {
        foundInLeft = findPath(root->left, path, pathLen, name);
    }
    if (foundInLeft) {
        return 1;
    }
    int foundInRight = 0;
    if (root->right != NULL) {
        foundInRight = findPath(root->right, path, pathLen, name);
    }
    if (foundInRight) {
        return 1;
    }
    (*pathLen)--;
    return 0;
}

const char* findLCA(Satellite *root, char **names, int numNames) {
    if (root == NULL) {
        return NULL;
    }
    if (numNames <= 0 || names == NULL) {
        return NULL;
    } // Path storage with additional validation
    char ***pathStorage = (char***)malloc(numNames * sizeof(char**));
    if (pathStorage == NULL) {
        return NULL;
    }
    int *pathLengths = (int*)calloc(numNames, sizeof(int));
    if (pathLengths == NULL) {
        free(pathStorage);
        return NULL;
    } // Initialize all path pointers to NULL
    for (int i = 0; i < numNames; i++) {
        pathStorage[i] = NULL;
    } // Find paths with comprehensive error handling
    for (int i = 0; i < numNames; i++) {
        pathStorage[i] = (char**)malloc(MAX_SATELLITES * sizeof(char*));
        if (pathStorage[i] == NULL) {
            for (int j = 0; j < i; j++) {
                if (pathStorage[j] != NULL) {
                    free(pathStorage[j]);
                }
            }
            free(pathStorage);
            free(pathLengths);
            return NULL;
        } // Find path with additional verification
        int found = findPath(root, pathStorage[i], &pathLengths[i], names[i]);
        if (!found || pathLengths[i] <= 0) {
            for (int j = 0; j <= i; j++) {
                if (pathStorage[j] != NULL) {
                    free(pathStorage[j]);
                }
            }
            free(pathStorage);
            free(pathLengths);
            return NULL;
        }
    }     // Determine minimum path length with extra checks
    int minimumLength = pathLengths[0];
    for (int i = 1; i < numNames; i++) {
        if (pathLengths[i] < minimumLength) {
            minimumLength = pathLengths[i];
        }
        if (minimumLength <= 0) {
            break;
        }
    }
    int lcaPosition = 0;
    bool matching = true;
    while (lcaPosition < minimumLength && matching) {
        char *referenceNode = pathStorage[0][lcaPosition];
        if (referenceNode == NULL) {
            matching = false;
            break;
        }
        for (int i = 1; i < numNames; i++) {
            if (pathStorage[i][lcaPosition] == NULL || 
                strcmp(referenceNode, pathStorage[i][lcaPosition]) != 0) {
                matching = false;
                break;
            }
        }
        if (matching) {
            lcaPosition++;
        }
    }
    lcaPosition = (lcaPosition > 0) ? lcaPosition - 1 : 0;
    const char *result = NULL;
    if (lcaPosition >= 0 && lcaPosition < pathLengths[0] && pathStorage[0][lcaPosition] != NULL) {
        result = pathStorage[0][lcaPosition];
    }
    for (int i = 0; i < numNames; i++) {
        if (pathStorage[i] != NULL) {
            free(pathStorage[i]);
        }
    }
    free(pathStorage);
    free(pathLengths);

    return result;
}

void Task4(FILE *input, FILE *output) {
    int num_satellites = 0;
    if (fscanf(input, "%d", &num_satellites) != 1) {
        fprintf(stderr, "Unable to read satellite count\n");
        return;
    }
    if (num_satellites < 1 || num_satellites > MAX_SATELLITES) {
        fprintf(stderr, "Satellite count out of valid range (1-%d)\n", MAX_SATELLITES);
        return;
    }
    char *satellite_names[MAX_SATELLITES] = {NULL};
    int frequency_values[MAX_SATELLITES] = {0};
    char input_buffer[1024] = {0};
    for (int current_sat = 0; current_sat < num_satellites; current_sat++) {
        int scan_result = fscanf(input, "%d %1023s", &frequency_values[current_sat], input_buffer);
        if (scan_result != 2 || frequency_values[current_sat] < 0) {
            fprintf(stderr, "Invalid data for satellite %d\n", current_sat + 1);
            for (int i = current_sat - 1; i >= 0; i--) {
                if (satellite_names[i]) {
                    free(satellite_names[i]);
                    satellite_names[i] = NULL;
                }
            }
            return;
        }
        satellite_names[current_sat] = strdup(input_buffer);
        if (satellite_names[current_sat] == NULL) {
            for (int i = 0; i < current_sat; i++) {
                if (satellite_names[i]) {
                    free(satellite_names[i]);
                    satellite_names[i] = NULL;
                }
            }
            return;
        }
    }
    int num_problematic = 0;
    if (fscanf(input, "%d", &num_problematic) != 1 || num_problematic <= 0) {
        for (int i = 0; i < num_satellites; i++) {
            if (satellite_names[i]) {
                free(satellite_names[i]);
                satellite_names[i] = NULL;
            }
        }
        return;
    }
    int ch;
    while ((ch = fgetc(input)) != '\n' && ch != EOF);
    char *problematic_names[MAX_SATELLITES] = {NULL};
    for (int current_prob = 0; current_prob < num_problematic; current_prob++) {
        if (!fgets(input_buffer, sizeof(input_buffer), input)) {
            fprintf(stderr, "Error reading problematic satellite %d\n", current_prob + 1);
            for (int i = 0; i < num_satellites; i++) {
                if (satellite_names[i]) {
                    free(satellite_names[i]);
                    satellite_names[i] = NULL;
                }
            }
            for (int i = 0; i < current_prob; i++) {
                if (problematic_names[i]) {
                    free(problematic_names[i]);
                    problematic_names[i] = NULL;
                }
            }
            return;
        }
        size_t len = strlen(input_buffer);
        if (len > 0 && input_buffer[len-1] == '\n') {
            input_buffer[len-1] = '\0';
        }
        problematic_names[current_prob] = strdup(input_buffer);
        if (problematic_names[current_prob] == NULL) {
            fprintf(stderr, "Memory allocation failed for problematic satellite\n");
            for (int i = 0; i < num_satellites; i++) {
                if (satellite_names[i]) {
                    free(satellite_names[i]);
                    satellite_names[i] = NULL;
                }
            }
            for (int i = 0; i < current_prob; i++) {
                if (problematic_names[i]) {
                    free(problematic_names[i]);
                    problematic_names[i] = NULL;
                }
            }
            return;
        }
    }
    Satellite *huffman_tree = buildHuffmanTree(satellite_names, frequency_values, num_satellites);
    if (huffman_tree == NULL) {
        for (int i = 0; i < num_satellites; i++) {
            if (satellite_names[i]) {
                free(satellite_names[i]);
                satellite_names[i] = NULL;
            }
        }
        for (int i = 0; i < num_problematic; i++) {
            if (problematic_names[i]) {
                free(problematic_names[i]);
                problematic_names[i] = NULL;
            }
        }
        return;
    }
    const char *lca_result = findLCA(huffman_tree, problematic_names, num_problematic);
    if (lca_result != NULL) {
        fprintf(output, "%s", lca_result);
    } else {
        fprintf(output, "NOT FOUND");
    }
    freeTree(huffman_tree);
    for (int i = 0; i < num_satellites; i++) {
        if (satellite_names[i]) {
            free(satellite_names[i]);
            satellite_names[i] = NULL;
        }
    }
    for (int i = 0; i < num_problematic; i++) {
        if (problematic_names[i]) {
            free(problematic_names[i]);
            problematic_names[i] = NULL;
        }
    }
}

int findGenericPath(void* start_node, int node_type, PathNode* path, int* path_len, const char* target) {
    PathNode current_entry;
    current_entry.node = start_node;
    current_entry.type = node_type;
    path[*path_len] = current_entry;
    *path_len += 1;
    int found = 0;  // Result flag
    int name_match = 0;  // Name comparison result
    switch (node_type) {
        case NODE_TYPE_HUFFMAN: {
            Satellite* huff_node = (Satellite*)start_node;
            name_match = strcmp(huff_node->name, target);
            if (name_match == 0) {
                found = 1;
                break;
            }
            if (huff_node->left != NULL) {
                found = findGenericPath(huff_node->left, NODE_TYPE_HUFFMAN, 
                                      path, path_len, target);
                if (found) break;
            }
            if (!found && huff_node->right) {
                found |= findGenericPath(huff_node->right, NODE_TYPE_HUFFMAN, 
                                       path, path_len, target);
                if (found) break;
            }
            if (!found && huff_node->multiway_root) {
                found = findGenericPath(huff_node->multiway_root, 
                                       NODE_TYPE_MULTIWAY, path, path_len, target);
            }
            break;
        }
        case NODE_TYPE_MULTIWAY: {
            MultiWayNode* mw_node = (MultiWayNode*)start_node;
            if (strcmp(target, mw_node->name) == 0) {
                found = 1;
                break;
            }
            if (mw_node->parent) {
                int should_check_parent = 1;
                if (*path_len >= 2) {
                    should_check_parent = (mw_node->parent != path[*path_len - 2].node);
                }
                if (should_check_parent) {
                    found = findGenericPath(mw_node->parent, NODE_TYPE_MULTIWAY, 
                                          path, path_len, target);
                    if (found) break;
                }
            }
            int child_index = 0;
            while (!found && child_index < mw_node->num_children) {
                void* child = mw_node->children[child_index];
                if (child) {
                    int should_check_child = 1;
                    if (*path_len >= 2) {
                        should_check_child = (child != path[*path_len - 2].node);
                    }
                    if (should_check_child) {
                        found = findGenericPath(child, NODE_TYPE_MULTIWAY, 
                                              path, path_len, target);
                    }
                }
                child_index++;
            }
            break;
        }
    }
    if (!found) {
        *path_len -= 1;
    }
    return found;
}

Satellite* findHuffmanNode(Satellite* root, const char* name) {
    Satellite* stack[MAX_SATELLITES];
    int top = -1;
    stack[++top] = root;
    while (top >= 0) {
        Satellite* current = stack[top--];
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        if (current->right) {
            stack[++top] = current->right;
        }
        if (current->left) {
            stack[++top] = current->left;
        }
    }
    return NULL;  // Not found
}

GenericNodeRef findNodeByName(GenericNodeRef raw_current, const char* name) {
    if (name == NULL || strlen(name) == 0) {
        return (GenericNodeRef){.ptr = NULL, .node_tip = 0};
    }
    GenericNodeRef current_ref = raw_current;
    int node_type = current_ref.node_tip;
    if (node_type == NODE_TYPE_HUFFMAN) {
        Satellite* current = (Satellite*) current_ref.ptr;
        Satellite* current_again = (Satellite*) raw_current.ptr;
        if (strcmp(current->name, name) == 0 || strcmp(current_again->name, name) == 0) {
            return current_ref;
        }
        GenericNodeRef res = {.ptr = NULL, .node_tip = 0};
        GenericNodeRef temp_result;
        if (current->left != NULL) {
            GenericNodeRef left_ref = {current->left, NODE_TYPE_HUFFMAN};
            temp_result = findNodeByName(left_ref, name);
            if (temp_result.ptr != NULL) {
                res = temp_result;
                return res;
            }
        }
        if (current->right) {
            temp_result = findNodeByName((GenericNodeRef){current->right, NODE_TYPE_HUFFMAN}, name);
            if (temp_result.ptr) {
                return temp_result;
            }
        }
        void* multiway_ptr = current->multiway_root;
        if (multiway_ptr) {
            GenericNodeRef multiway_ref;
            multiway_ref.ptr = multiway_ptr;
            multiway_ref.node_tip = NODE_TYPE_MULTIWAY;
            res = findNodeByName(multiway_ref, name);
            if (res.ptr) {
                return res;
            }
        }
        return (GenericNodeRef){.ptr = NULL, .node_tip = 0};
    } else {
        MultiWayNode* current = (MultiWayNode*)(raw_current.ptr);
        bool name_matches = strcmp(current->name, name) == 0;
        if (name_matches == true) {
            return raw_current;
        }
        GenericNodeRef final_result = {.ptr = NULL, .node_tip = 0};
        GenericNodeRef intermediate_result;
        int child_count = current->num_children;
        for (int i = 0; i < child_count; i++) {
            int child_index = i;
            void* child_ptr = current->children[child_index];
            if (child_ptr) {
                intermediate_result = findNodeByName(
                    (GenericNodeRef){child_ptr, NODE_TYPE_MULTIWAY}, name);
                if (intermediate_result.ptr != NULL) {
                    final_result = intermediate_result;
                    return final_result;
                }
            }
        }

        return (GenericNodeRef){.ptr = NULL, .node_tip = 0};
    }
}

void Task5(FILE* input, FILE* output) {
    int satellite_count = 0;
    if (fscanf(input, "%d", &satellite_count) != 1) {
        fprintf(stderr, "Unable to read satellite count\n");
        return;
    }
    if (satellite_count <= 0 || satellite_count > MAX_SATELLITES) {
        fprintf(stderr, "Satellite count out of valid range\n");
        return;
    }
    int n = satellite_count;
    char *satellite_names[MAX_SATELLITES] = {0};
    int frequency_data[MAX_SATELLITES] = {0};
    char temp_buffer[1024] = {0};

    // Read satellite data
    for (int i = 0; i < n; i++) {
        if (fscanf(input, "%d %1023s", &frequency_data[i], temp_buffer) != 2 || frequency_data[i] < 0) {
            fprintf(stderr, "Data read failure for satellite %d\n", i+1);
            for (int j = 0; j < i; j++) free(satellite_names[j]);
            return;
        }
        satellite_names[i] = strdup(temp_buffer);
        if (!satellite_names[i]) {
            fprintf(stderr, "Memory allocation error for satellite name\n");
            for (int j = 0; j <= i; j++) free(satellite_names[j]);
            return;
        }
    }

    Satellite* huffman_root = buildHuffmanTree(satellite_names, frequency_data, n);
    if (!huffman_root) {
        for (int i = 0; i < n; i++) free(satellite_names[i]);
        return;
    }

    // Helper function for cleanup
    void cleanup(Satellite* root, char* names[], int count) {
        if (root) freeTree(root);
        for (int i = 0; i < count; i++) free(names[i]);
    }

    int multiway_tree_count = 0;
    if (fscanf(input, "%d", &multiway_tree_count) != 1) {
        fprintf(stderr, "Failed to read multi-way tree count\n");
        cleanup(huffman_root, satellite_names, n);
        return;
    }

    bool success = true;
    for (int tree_idx = 0; tree_idx < multiway_tree_count && success; tree_idx++) {
        char huffman_node_name[1024] = {0};
        if (fscanf(input, "%1023s", huffman_node_name) != 1) {
            fprintf(stderr, "Error reading Huffman node reference\n");
            success = false;
            break;
        }

        int root_frequency = 0;
        char root_node_name[1024] = {0};
        if (fscanf(input, "%d %1023s", &root_frequency, root_node_name) != 2) {
            success = false;
            break;
        }

        MultiWayNode* multiway_root = newMultiWayNode(root_node_name, root_frequency);
        if (!multiway_root) {
            fprintf(stderr, "Multi-way node creation failed\n");
            success = false;
            break;
        }

        Satellite* huffman_node = findHuffmanNode(huffman_root, huffman_node_name);
        if (!huffman_node) {
            freeMultiWayTree(multiway_root);
            continue;
        }
        huffman_node->multiway_root = multiway_root;

        int parent_count = 0;
        if (fscanf(input, "%d", &parent_count) != 1) {
            fprintf(stderr, "Invalid parent count\n");
            freeMultiWayTree(multiway_root);
            success = false;
            break;
        }

        for (int p = 0; p < parent_count && success; p++) {
            char parent_name[1024] = {0};
            if (fscanf(input, "%1023s", parent_name) != 1) {
                fprintf(stderr, "Parent name read error\n");
                success = false;
                break;
            }

            int child_count = 0;
            if (fscanf(input, "%d", &child_count) != 1) {
                success = false;
                break;
            }

            GenericNodeRef parent_ref = findNodeByName(
                (GenericNodeRef){.ptr = huffman_root, .node_tip = NODE_TYPE_HUFFMAN},
                parent_name
            );
            if (!parent_ref.ptr || parent_ref.node_tip != NODE_TYPE_MULTIWAY) {
                success = false;
                break;
            }

            MultiWayNode* parent_node = (MultiWayNode*)parent_ref.ptr;
            parent_node->children = malloc(child_count * sizeof(MultiWayNode*));
            if (!parent_node->children) {
                fprintf(stderr, "Child allocation failed\n");
                success = false;
                break;
            }
            parent_node->num_children = child_count;

            for (int c = 0; c < child_count && success; c++) {
                int child_freq = 0;
                char child_name[1024] = {0};
                if (fscanf(input, "%d %1023s", &child_freq, child_name) != 2) {
                    success = false;
                    break;
                }
                parent_node->children[c] = newMultiWayNode(child_name, child_freq);
                if (!parent_node->children[c]) {
                    success = false;
                    break;
                }
                parent_node->children[c]->parent = parent_node;
            }
        }
    }

    if (!success) {
        cleanup(huffman_root, satellite_names, n);
        return;
    }

    char start_node[1024] = {0}, end_node[1024] = {0};
    if (fscanf(input, "%1023s %1023s", start_node, end_node) != 2) {
        cleanup(huffman_root, satellite_names, n);
        return;
    }

    PathNode first_path[MAX_SATELLITES * 2] = {0};
    PathNode second_path[MAX_SATELLITES * 2] = {0};
    int first_path_length = 0, second_path_length = 0;
    bool path1_found = findGenericPath(huffman_root, NODE_TYPE_HUFFMAN, first_path, &first_path_length, start_node);
    bool path2_found = findGenericPath(huffman_root, NODE_TYPE_HUFFMAN, second_path, &second_path_length, end_node);

    if (!path1_found || !path2_found) {
        fprintf(output, "NOT FOUND\n");
        cleanup(huffman_root, satellite_names, n);
        return;
    }

    int common_path_segments = 0;
    while (common_path_segments < first_path_length && 
           common_path_segments < second_path_length && 
           first_path[common_path_segments].node == second_path[common_path_segments].node) {
        common_path_segments++;
    }
    fprintf(output, "%d\n", (first_path_length - common_path_segments) + (second_path_length - common_path_segments));

    cleanup(huffman_root, satellite_names, n);
}

int main(int argc, char *argv[]) {
    FILE *input = fopen(argv[2], "r");
    if (!input) {
        perror("Error opening input file");
        return 1;
    }
    FILE *output = fopen(argv[3], "w");
    if (!output) {
        perror("Error opening output file");
        fclose(input);
        return 1;
    }
    switch (argv[1][2]) {
        case '1': Task1(input, output); break;
        case '2': Task2(input, output); break;
        case '3': Task3(input, output); break;
        case '4': Task4(input, output); break;
        case '5': Task5(input, output); break;
        default:
            fprintf(stderr, "Invalid task number\n");
            break;
    }
    fclose(input);
    fclose(output);
    return 0;
}