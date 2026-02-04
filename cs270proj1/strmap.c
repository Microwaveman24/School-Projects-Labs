#include "strmap.h"

#include <stdlib.h>

strmap_t *strmap_create(int numbuckets){
    strmap_t *map;
    //allocate big boy srtuct
    map = malloc(sizeof(strmap_t));
    if (map == NULL)
        return NULL;
    //allocate little boy struct
    map->strmap_buckets = calloc(numbuckets, sizeof(smel_t *));
    if (map->strmap_buckets == NULL) {
        free(map);
        return NULL;
    }
    map->strmap_size = 0;
    map->strmap_nbuckets = numbuckets;
    return map;
}


//helper hash function
int hash_function(char *s)
{
    int hash = 0;
    while (*s) {
        hash = hash * 42 + (unsigned char)*s;
        s++;
    }
    return hash;
}


void *strmap_put(strmap_t *m, char *key, void *value){
    smel_t *cur; // pointer to a little boy struct going inside big boy
    unsigned int bucket_index = hash_function(key) % m->strmap_nbuckets; // get the bucket its gonna be in

    cur = m->strmap_buckets[bucket_index]; //traversing the linked list of buckets

    while(cur != NULL){
        if (cur == NULL) return NULL;
        if (strmp(cur->sme_key,*key) == 0){
            //same key so we need to return the old one and then replace it
            //create pointer to old value to then return
            void *old_value = cur->sme_value;
            cur->sme_value = value;
            return old_value;
        }
        cur = cur->sme_next;
    }

    //create entirely new thing if above case never happens
    //cur is currently at the top of the bucket so we need to create some new memory

    cur = malloc(sizeof(smel_t));
    if (cur == NULL) return NULL;

    cur->sme_key = key;
    cur->sme_value = value;

    //insert at head of bucket
    cur->sme_next = m->strmap_buckets[bucket_index];
    //then alter the index
    m->strmap_buckets[bucket_index] = cur;

    m->strmap_size++;

    return NULL;
}

void *strmap_get(strmap_t *m, char *key){
    unsigned int bucket_index = hash_function(key) % m->strmap_nbuckets;
    //pointer to a smel_t struct
    smel_t *cur = m->strmap_buckets[bucket_index];
    //interate throughout the bucket checking if the keys are correct
    while(cur != NULL){
        if(strcmp(cur->sme_key, key) == 0){
            return cur->sme_value;
        }
        else {
            cur = cur->sme_next;
        }
    }
    //if the doesn't exist
    return NULL;
}

void *strmap_remove(strmap_t *m, char *key){
    //same code as above to locate and grab the right smel_t from right key

    
    unsigned int bucket_index = hash_function(key) % m->strmap_nbuckets;
    smel_t *prev_cur;
    smel_t *cur = m->strmap_buckets[bucket_index];
    //return value
    void *value;

    unsigned int i = 0;

    while(cur != NULL){
        if(strcmp(cur->sme_key, key) == 0){
            //head of bucket case
            if (i == 0){
                m->strmap_buckets[bucket_index] = cur->sme_next;
                value = cur->sme_value;
                free(cur);
                m->strmap_size--;
                return value;
            }else {
                //everything else
                prev_cur->sme_next = cur->sme_next;
                value = cur->sme_value;
                free(cur);
                m->strmap_size--;
                return value;
            }
        }
        else {
            prev_cur = cur;
            cur = cur->sme_next;
            i++;
        }
    }
    return NULL;
}

int strmap_getsize(strmap_t *m){
    return m->strmap_size;
}
int strmap_getnbuckets(strmap_t *m){
    return m->strmap_nbuckets;
}

