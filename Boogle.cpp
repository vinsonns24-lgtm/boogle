#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h> 

#define ALPHABET_SIZE 26
#define MAX_WORD_LENGTH 100
#define MAX_DESC_LENGTH 255

struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    char *description; 
    bool isEndOfWord;
};

struct TrieNode *createNode(void) {
    struct TrieNode *pNode = (struct TrieNode *)malloc(sizeof(struct TrieNode));
    if (pNode) {
        pNode->isEndOfWord = false;
        pNode->description = NULL; 
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            pNode->children[i] = NULL;
        }
    }
    return pNode;
}

void collectWordsFromNode(struct TrieNode *node, char *prefix, int *count);

struct TrieNode *findNode(struct TrieNode *root, const char *word) {
    struct TrieNode *pCrawl = root;
    for (int i = 0; word[i]; i++) {
        int index = tolower(word[i]) - 'a';
        if (index < 0 || index >= ALPHABET_SIZE) continue;
        if (!pCrawl->children[index]) {
            return NULL; 
        }
        pCrawl = pCrawl->children[index];
    }
    return pCrawl;
}

void releaseSlangWord(struct TrieNode *root) {
    char word[MAX_WORD_LENGTH];
    char desc[MAX_DESC_LENGTH];

    do {
        printf("Input a new slang word [Must be more than 1 characters and contains no space]: ");
       	fgets(word, sizeof(word), stdin);
       	word[strcspn(word, "\n")] = 0;
        if (strlen(word) > 1 && strchr(word, ' ') == NULL) {
            break;
        }
    } while (true);

    do {
        printf("Input a new slang word description [Must be more than 2 words]: ");
        fgets(desc, sizeof(desc), stdin);
        desc[strcspn(desc, "\n")] = 0;

        int wordCount = 0;
        for (int i = 0; desc[i] != '\0'; i++) {
            if (desc[i] == ' ' && desc[i+1] != ' ' && desc[i+1] != '\0') {
                wordCount++;
            }
        }
        if (wordCount >= 2) { 
            break;
        }

    } while (true);

    struct TrieNode *pCrawl = root;
    for (int i = 0; word[i]; i++) {
        int index = tolower(word[i]) - 'a';
        if (index < 0 || index >= ALPHABET_SIZE) continue;
        if (!pCrawl->children[index]) {
            pCrawl->children[index] = createNode();
        }
        pCrawl = pCrawl->children[index];
    }

    bool existed = pCrawl->isEndOfWord;
    pCrawl->isEndOfWord = true;

    if (pCrawl->description != NULL) {
        free(pCrawl->description); 
    }
    pCrawl->description = (char *)malloc(strlen(desc) + 1);
    strcpy(pCrawl->description, desc);

    if (existed) {
        printf("\nSuccessfully updated a slang word.\n"); 
    } else {
        printf("\nSuccessfully released new slang word.\n"); 
    }
}

void searchSlangWord(struct TrieNode *root) {
    char word[MAX_WORD_LENGTH];

    do {
        printf("Input a slang word to be searched [Must be more than 1 characters and contains no space]: ");
        fgets(word, sizeof(word), stdin);
       	word[strcspn(word, "\n")] = 0;
        if (strlen(word) > 1 && strchr(word, ' ') == NULL) {
            break;
        }
       
    } while (true);

    struct TrieNode *node = findNode(root, word);

    if (node && node->isEndOfWord) {
        printf("\nSlang word  : %s\n", word);
        printf("Description : %s\n\n", node->description); 
    } else {
        printf("\nThere is no word \"%s\" in the dictionary.\n", word); 
    }
}

void collectWordsFromNode(struct TrieNode *node, char *prefix, int *count) {
    if (node == NULL) return;

    if (node->isEndOfWord) {
        printf("%d. %s\n", (*count)++, prefix);
    }

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i]) {
            char newPrefix[MAX_WORD_LENGTH];
            sprintf(newPrefix, "%s%c", prefix, 'a' + i);
            collectWordsFromNode(node->children[i], newPrefix, count);
        }
    }
}

void viewWordsWithPrefix(struct TrieNode *root) {
    char prefix[MAX_WORD_LENGTH];
    printf("Input a prefix to be searched: ");
    scanf("%s", prefix);
    getchar();

    struct TrieNode *prefixNode = findNode(root, prefix);

    if (!prefixNode) {
        printf("\nThere is no prefix \"%s\" in the dictionary.\n", prefix); 
        return;
    }

    printf("\nWords starts with \"%s\":\n", prefix); 
    int count = 1;
    collectWordsFromNode(prefixNode, prefix, &count);
    if (count == 1 && !prefixNode->isEndOfWord) { 
         printf("There are no complete words starting with the prefix \"%s\".\n", prefix);
    }
}

bool isTrieEmpty(struct TrieNode *root) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (root->children[i]) {
            return false;
        }
    }
    return true;
}

void viewAllWords(struct TrieNode *root) {
    if (isTrieEmpty(root)) {
        printf("\nThere is no slang word yet in the dictionary.\n"); 
        return;
    }

    printf("\nList of all slang words in the dictionary:\n"); 
    int count = 1;
    char prefix[1] = ""; 
    collectWordsFromNode(root, prefix, &count);
}

void pressEnterToContinue() {
    printf("Press enter to continue...");
    getchar();
}

void freeTrie(struct TrieNode *node) {
    if (node == NULL) return;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        freeTrie(node->children[i]);
    }
    if (node->description) {
        free(node->description);
    }
    free(node);
}

void printMenu() {
    printf("\nBoogle Slang Word\n");
    printf("=======================\n");
    printf("1. Release a new slang word\n");
    printf("2. Search a slang word\n");
    printf("3. View all slang words starting with a certain prefix\n");
    printf("4. View all slang words\n");
    printf("5. Exit\n");
    printf(">> ");
}

int main() {
    struct TrieNode *root = createNode();
    int choice = 0;

    do {
        printMenu();
        if(scanf("%d", &choice) != 1) {
            choice = 0; 
        }
        
        while (getchar() != '\n');
        
        switch (choice) {
            case 1:
                releaseSlangWord(root);
                pressEnterToContinue();
                break;
            case 2:
                searchSlangWord(root);
                pressEnterToContinue();
                break;
            case 3:
                viewWordsWithPrefix(root);
                pressEnterToContinue();
                break;
            case 4:
                viewAllWords(root);
                pressEnterToContinue();
                break;
            case 5:
                printf("\nThank you... Have a nice day :)\n"); 
                break;
            default:
                printf("Invalid choice. Please enter a number between 1 and 5.\n");
                pressEnterToContinue();
                break;
        }
    } while (choice != 5);
    
    freeTrie(root); 
    return 0;
}
