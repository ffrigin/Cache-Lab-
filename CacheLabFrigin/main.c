#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Line{ //struct to parse line
    char validBit;
    long long tagBits;
    int LFUCount;
    int LRUCount;
};

// global variables
struct Line **cache;
int hitCount;
int missCount;
int cycles;
int hitTime;
int missPenalty;

void LRU(struct Line *l, int E, long long t){//Least Recently Used Replacement Policy
    int check = 0;//checker
    int index;//index of current cache line
    for(int i = 0; i < E; i++){//iterate through all cache lines in a set
        if(l[i].LRUCount > check){//check if current value is less than least recently used
            check = l[i].LRUCount;//replace checks value with the least recently used cache line
            index = i;//save index #
        }
    }
    l[index].LRUCount = 0;//reset the counter
    l[index].tagBits = t;//set the tagbits to inputed tagbits
}

void LFU(struct Line *l, int E, long long t){//Least Frequently Used Replacement Policy
    int check = l[0].LFUCount;//check saved to least recently used value
    int index;//index of current cache line
    for(int i = 0; i < E; i++){//iterate through each line in the set
        if(l[i].LFUCount < check){//check if current value is less than least recently used
            check = l[i].LFUCount;//replace checks value with the least recently used cache line
            index = i;//save index #
        }
    }
    l[index].LFUCount = 0;//reset the counter
    l[index].tagBits = t;//set the tagbits to inputed tagbits
}

int policyChecker(char p[]){ //Checks which policy is in use
    if(p[1] == 'F'){//just need to check the middle character
        return 0;
    } else {
        return 1;
    }
}

void policyInc(struct Line *l, char p[]){//increments the policy counter
    if(p[1] == 'F'){
        l->LFUCount++;
    } else {
        l->LRUCount--;
    }
}

void simulation(int S, int E, int B, int m, char policy[]){
    int s = (int)log2f((float)S);// calculate set index bits
    int b = (int)log2f((float)B);// calculate block offset bits
    int t = m - (s + b);// calculate tag bits

    long long input;//intitalize input, this is the hexadecimal input

    while(input != -1){//-1 user input ends the simulation
        scanf("%10llx", &input);
        if(input == -1){//once it ends, calculate the miss rate and total cycles
            printf("%d %d\n", (missCount * 100) / (missCount + hitCount), cycles);// print the miss rate and total cycles
            free(cache);//free the memory!
            exit(0);
        }
        int getSetIndex = (input >> b) & (S - 1); //get set index of the hexadecimal using a MASK
        long long setTag = (input >> (s + b)) & ((1 << t) - 1); //get the tag of the hexadecimal using a MASK
        struct Line *cLine = cache[getSetIndex];
        if(E == 1){ // check if a direct-mapped cache
            if((cLine->validBit == '0') || (cLine->validBit == '1' && cLine->tagBits != setTag)){// checking if a miss
                printf("%llx M\n", input);//print M
                cLine->validBit = '1';//set validbit to 1
                cLine->tagBits = setTag;//set the tagbits to setTag
                missCount++;//increment the miss count
                cycles += missPenalty + hitTime;//add the misspentalty to the hittime, then add and assign to cycles
            } else {//its a hit!
                printf("%llx H\n", input);//print H
                hitCount ++;//increment the hit count
                cycles += hitTime;// add the hittime to cycles
            }
        } else { //check if set associative and fully associative
            for(int i = 0; i < E; i++){
                cLine[i].LRUCount++;
            }

            int cacheLineCheck = 0;//keep track of number of cache lines checked.

            for(int i = 0; i < E; i++){
                if(cLine[i].validBit == '0'){//check if miss
                    printf("%llx M\n", input);//print m
                    cLine[i].validBit = '1';//set valid to 1
                    cLine[i].tagBits = setTag;//set tagbit to settag
                    cLine[i].LRUCount = 0;//reset the count
                    cLine[i].LFUCount = 0;//reset the count
                    missCount++;//increment the count
                    cycles += missPenalty + hitTime;
                    break;
                } else if(cLine[i].tagBits != setTag){//increment the line checker if tag not equal set.
                    cacheLineCheck++;
                }else {
                    printf("%llx H\n", input);//its a hit!
                    policyInc(&cLine[i], policy);
                    hitCount ++;
                    cycles += hitTime;
                    break;
                }
                if(cacheLineCheck == E){//check if the number of cache lines is equal to inputed E
                    missCount++;
                    cycles += missPenalty + hitTime;
                    if(policyChecker(policy)){//apply the LRU policy
                        LRU(cLine, E, setTag);
                    } else {//apply the LFU policy
                        LFU(cLine, E, setTag);
                    }
                }
            }
        }
    }
}

int main(void){
    int S, E, B, m;// S= number of set, E= Number of lines per set, B= Block size, m= Number of address bits
    char RP[3];//RP= replacement property, either Least Frequently Used (LFU), or Least Recently Used (LRU)

    scanf("%d %d %d %d %s %d %d", &S, &E, &B, &m, RP, &hitTime, &missPenalty);// initial input
    cache = (struct Line **)calloc(S, sizeof(struct Line));//allocate memory based of number of sets and the size of Line
    for (int i = 0; i < S; i++){//allocate memory recursively based off the number of lines per set and the size of struct Line
        cache[i] = calloc(E, sizeof(struct Line));
        for (int j = 0; j < E; j++){//set valid bits to char 0 (avoid null errors)
            cache[i][j].validBit = '0';
        }
    }
    simulation(S, E, B, m, RP);//pass values into the simulation
    return 0;
}