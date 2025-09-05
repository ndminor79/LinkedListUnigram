/*
Nicholas Minor
ndminor
Description: This program takes in a file input and outputs the Unigram data model for that input file based on logarithmic probability
*/




#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <ctype.h>

// Maximum length of words that we support
#define MAX_WORD_LEN 255

// Represents a single entry in a bucket's null-terminated linked list
// You should NOT modify this data type
typedef struct node
{
    char* word;  	 // Null-terminated string for this word
    unsigned int count;  // How often we saw this word in the training file
    struct node* next;   // Pointer to next Node in this bucket
} Node;

// Function prototypes, this allows the function implementations to appear in any order in the file
// You will implement these functions:
unsigned int hashString(const char* str);
double calcUnigramLogProb(unsigned int count, unsigned long total);
void uppercaseAndStrip(char* dest, const char* src);





/*
This function takes in a string and outputs a hashed int value based on the formula: s[0]*31^(n-1) + s[1]*31^(n-2) + ... + s[n-1]
*/
unsigned int hashString(const char* str) 
{
	
	unsigned int hash = 0;
	int length = strlen(str);
	for(int i = 0; i < length; i++)
	{
		
		hash = 31 * hash + str[i];
		
	}
	return hash;
}



/*
This function calculates the unigram probability for a given word by using the formula: log(count) - log(total)
*/
double calcUnigramLogProb(unsigned int count, unsigned long total) 
{
	
	double logProb = 0.0;
	logProb = log10(count) - log10(total);
	return logProb;
	
}



/*
This function 
*/
void uppercaseAndStrip(char* dest, const char* src)
{
	
	
	int srcCounter = 0;
	int destCounter = 0;
	while(src[srcCounter] != '\0')
	{
		if((src[srcCounter] >= 65 && src[srcCounter] <= 90) || src[srcCounter] == 39)
		{
			dest[destCounter] = src[srcCounter];
			destCounter++;
		}
		
		else if(src[srcCounter] >= 97 && src[srcCounter] <= 122)	
		{
			dest[destCounter] = src[srcCounter] - 32;
			destCounter++;
		}
		
		srcCounter++;
		
	}	
	dest[destCounter] = '\0';
	
}

// Test function prototypes, you should NOT modify these
void testHashString();
void testCalcUnigramLogProb();
void testUppercaseAndStrip();
void testFillAllPrintable(char* str);

// Fill an array entry with all printable ASCII characters
void testFillAllPrintable(char* str)
{
    // Create a maximum size string with all printable ASCII characters
    int index = 0;
    char ch = ' ';
    while (index < MAX_WORD_LEN)
    {
        str[index] = ch;
        ch++;
        if (ch > 126)
        {
            ch = ' ';
        }
        index++;
    }
}

// Test function for the hashString function
void testHashString()
{
    char tests[][MAX_WORD_LEN + 1] = {"BAD", "DAB", "GOODFELLOWS", "WRITERSHIP", "a", "A", "abcdefghijklmnopqrstuvwxyz", "1234567890!@#$%^&*()", "", ""};
    testFillAllPrintable(tests[8]);
    
    int i = 0;
    while (strlen(tests[i]) > 0)
    {
        printf("\"%s\" -> %u\n", tests[i], hashString(tests[i]));
        i++;
    }
}

// Test function for the calcUnigramLogProb function
void testCalcUnigramLogProb()
{
    const int SIZE = 10;
    unsigned int  counts[] = { 5 ,  50 ,   1,    1,   1234,   0 , 100, 1, 1        , UINT_MAX - 10000 };
    unsigned long totals[] = {10 , 100 , 100, 2000, 567890, 123 , 100, 1, ULONG_MAX, UINT_MAX         };
    
    for (int i = 0; i < SIZE; i++)
    {
        printf("%5u %7lu -> %9.6f\n", counts[i], totals[i], calcUnigramLogProb(counts[i], totals[i]));
    }
}

// Test function for the stripLower function
void testUppercaseAndStrip()
{
    char tests[][MAX_WORD_LEN + 1] = {"b", "B", "bad", "BAD", "BaD", "CAN'T", "well-done", "!L00K-", "1234567890", "abcdefghijklmnopqrstuvwxyz", "", ""};
    char dest[MAX_WORD_LEN + 1];
    testFillAllPrintable(tests[10]);
    
    int i = 0;
    while (strlen(tests[i]) > 0)
    {
        printf("\"%s\" (len %zu) -> ", tests[i], strlen(tests[i]));
        uppercaseAndStrip(dest, tests[i]);
        printf("\"%s\" (len %zu)\n", dest, strlen(dest));
        i++;
    }
}

int main(int argc, char** argv)
{
   // If no command line input we print out a help message and also run test functions
   if (argc <= 1)
   {
      printf("Usage: Unigram <hash table size> [debug]\n\n");
      testHashString();
      printf("\n");
      testCalcUnigramLogProb();
      printf("\n");
      testUppercaseAndStrip();
      return 0;
   }
   
   int bucketTotal = atoi(argv[1]); //bucketTotal = first arg

   if(bucketTotal < 1) //if the given hash size is not a positive integer
   {
	   printf("ERROR: Table size must be positive!\n");
	   return 0;
   }
   
   Node* buckets = malloc(sizeof(Node) * bucketTotal); //allocated memory for the buckets hash table
   for(int i = 0; i < bucketTotal; i++) //initializes all initial nodes of buckets hash table
   {
	
	   Node* newNode = malloc(sizeof(Node)); //allocated memory for the new node
	   newNode->count = 0;
	   newNode->next = NULL;
	   (buckets + i)->next = newNode;
	   (buckets + i)->word = NULL;
	  
   }
   
   Node* first = NULL;
   unsigned int hash = 0;
   char* key = NULL; 
   
   char dest[MAX_WORD_LEN + 1] = "";
   char currentString[MAX_WORD_LEN + 1] = "";
   int totalCount = 0;
   
   Node* currentNode = NULL;
   
   while(scanf("%s", currentString) > 0) //while there are words to scan in
   {
		
		
		
		uppercaseAndStrip(dest, currentString); //uppercases and strips unnecessary characters
		key = dest;
		hash = hashString(dest) % bucketTotal; //hash modulo bucket total
		
		
		if(hashString(dest) == 0) //if the destination is empty
		{
			continue;
		}
		
		if((buckets + hash)->count == 0) //if this is the first node in this linked list
		{
 
			(buckets + hash)->word = malloc(MAX_WORD_LEN + 1); //allocates space for the word
			strcpy((buckets + hash)->word, key); //copies the word into the word value of the node
			(buckets + hash)->count++; //sets the count to 1 on the first node
			(buckets + hash)->next = NULL; //sets the next node to NULL
			totalCount++; //increments the total count
		}
		else //else if this is not the first node in this linked list
		{
			currentNode = (buckets + hash);
			bool wordFound = 0; //flag for if the word already has an entry in the linked list
			
			while(currentNode != NULL) //while the current node is a valid node
			{
				if(strcmp(currentNode->word, key) == 0) //if the current node and the target node are the same word
				{
					currentNode->count++; //increments the word counter
					wordFound = 1; //sets the wordFound flag to true
					totalCount++; //increments the total count
					break;
				}
				currentNode = currentNode->next; //moves to the next node
			}
			
			if(wordFound != 1) //if the word is not found in the linked list
			{
				
				Node* word = malloc(sizeof(Node)); //creates a new node for the list
				word->word = malloc(MAX_WORD_LEN); 
				strcpy(word->word, key); //sets the new node's word to the current word
				word->count++; //sets the new node counter to 1
				word->next = first; //sets the next node to the previous first node
				first = word; //sets the new first node to this new node
				buckets = buckets + hash; //setting memory address
				buckets = first; //sets the first node in the bucket hash table to the new node
				buckets = buckets - hash;//resetting memory address
				totalCount++; //increments total count
				
			}
		}
   }
  
   if(argc == 2) //if the debug flag is not triggered
   {
	   for(int i = 0; i < bucketTotal; i++) //prints the probability followed by the word
	   {
		   Node* currentNode = (buckets + i);
		   while(currentNode != NULL)
		   {
			   if(currentNode->count != 0)
			   {
					printf("%.6f %s\n", calcUnigramLogProb(currentNode->count, totalCount), currentNode->word);
					
			   }
			   currentNode = currentNode->next;
		   }
	   }
   }
   
   if(argc > 2) //if the debug flag is triggered
   {
	   for(int i = 0; i < bucketTotal; i++) //prints "Word -> hash #, bucket #, count #"
	   {
		   Node* currentNode = (buckets + i);
		   while(currentNode != NULL)
		   {
			   if(currentNode->count != 0)
			   {
					printf("%s -> hash %d, bucket %d, count %d\n", currentNode->word, hashString(currentNode->word), i, currentNode->count);
					
			   }
			   currentNode = currentNode->next;
		   }
	   }
	   
	   
	   for(int i = 0; i < bucketTotal; i++) //prints the probability followed by the word
	   {
		   Node* currentNode = (buckets + i);
		   while(currentNode != NULL)
		   {
			   if(currentNode->count != 0)
			   {
					printf("%.6f %s\n", calcUnigramLogProb(currentNode->count, totalCount), currentNode->word);
					
			   }
			   currentNode = currentNode->next;
		   }
	   }
   }
	
	/*for(int i = 0; i < bucketTotal; i++)
	   {
		   Node* currentNode = (buckets + i);
		   while(currentNode != NULL)
		   {
			   Node* tempNode = currentNode;
			   currentNode = currentNode->next;
			   free(tempNode);
		   }
	   }*/
   
   
   return 0;
}

