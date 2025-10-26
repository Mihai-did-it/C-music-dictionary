#include "List.h"
#include "HashTable.h"
#include "Dictionary.h"


//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct Dictionary { //no need to change
    int slots;
    int size;
    ListPtr *hash_table;
} Dictionary;


// Helper function to find a node with a specific key in a list and return its index.
// Returns -1 if the key is not found.
static int find_key_index(ListPtr L, char *key) {
    for (int i = 0; i < lengthList(L); i++) {
        KVPair *pair = (KVPair *)getList(L, i);
        if (strcmp(pair->key, key) == 0) {
            return i;
        }
    }
    return -1;
}


//good
///makefile doesnt allow strdup//make own

char* my_strdup(const char* str){ //good
	if(!str){
    		return NULL;
    	}
	char* new_string;
	
    	size_t length= strlen(str);
    	length+=1;//NULLTERMINATOR
    	
    	new_string=malloc(length);

    	if(!new_string){
    		return NULL;
    	}
    	else{
        	strcpy(new_string, str);
    	}

    	return new_string;
    	
}


Dictionary *dictionary_create(int hash_table_size, void (*dataPrinter)(void *data)) {//good
	
	Dictionary *d = malloc( sizeof( Dictionary ));
	int count=0;
	
	if(d){
        	//d->size =hash_table_size;
        	
        	d->size=100;//apparently the size shouild be 100 //MAYBE CHANGE
        	
        	d->slots =hash_table_size;
        	
        	d->hash_table= malloc( sizeof(struct ListObj* )* hash_table_size);
        	
        	while(count <hash_table_size ){
            		d->hash_table[count]= createList(dataPrinter);
            		count+=1;
        	}
    	}
    	else
    	{
    		//error
    		//printf("err in dict create");
    		return NULL;
    	}
    	return d;
}

void dictionary_destroy(Dictionary *d) {

	int count=0;
	//here destroy the list, then free the hashtable, and then d
	//NULL POINTER!!!
	if(d){
		while(count<d->slots){
		
			destroyList(&d->hash_table[count]);
			count+=1;
			
		}
		free(d->hash_table);
		free(d);
		d=NULL;
	}
	else
	{
		printf("pointer null in dictionary destroy()");
	}	
}


bool dictionary_insert(Dictionary *D, KVPair *elem) {//NOT GOOD// WORKINGN NOW //NO DUPES CHECK

	if(!D){	
		return false;
	}
	
	if(!elem){	
		return false;
	}
	
    	unsigned int spot;
    	int hold;
    	
    	//printf("INSERTING");
    	
    	spot= ht_hash(elem->key,D->slots );
    	hold =find_key_index( D->hash_table[spot] , elem->key);
    	//i think dupes CANT be inserted (returnfalse)
    	if(hold != -1){
        	return false; //false for dupes
    	}
    	appendList( D->hash_table[spot] , elem );
    	D->size +=1;
    	return true;
}


KVPair *dictionary_delete(Dictionary *D, char *key) { //GOOD
/*
 * @brief Removes an entry from the dictionary, returning the removed KVPair. Returns NULL if the key is not in the dictionary.
 * 
 * @param D The dictionary to remove the entry from
 * @param key The key to remove
 	
 */
	unsigned int spot;
	int result;
	KVPair *store;
	if(!D){	
		//return false;
		return NULL;
	}
	
	if(!key){	
		//return false;
		return NULL;
	}
	
	spot=ht_hash(key, D->slots );

	result =find_key_index( D->hash_table[spot] ,key );
	
	//now delete ALSO store
	//
	
	if(result==-1){
		//RETURN NULL IF NOT INDICT
		//IF -1, its empty so nothing to do
		return NULL;
	}else{
		//rfeturn removed pair
		
		store= deleteList( D->hash_table[spot ], result); //should delete/return
		D->size+=-1;
		
	}
	
        return store;
}


KVPair *dictionary_find(Dictionary *D, char *k) {

	//@param D The dictionary to get the KVPair from
 	//@param k The key to find the KVPair for
 	// * @return KVPair* The KVPair found, or NULL.
 	//
 	unsigned int spot;
 	int result;
 	KVPair *store;
 	
	if(!D){	
		//return false;
		return NULL;
	}
	if(!k){	
		//return false;
		return NULL;
	}
	
	spot= ht_hash(k,D->slots );
	result =find_key_index( D->hash_table[spot] ,k );
	
	
	if( result==-1){
		//RETURN NULL IF NOT INDICT
		//IF -1, its empty so nothing to do
		return NULL;
	}else{
		
		store= getList( D->hash_table[spot], result );//should find/return
		//D->size+=-1;
	}
	
	return store;
}


void dictionary_print(Dictionary *D) {//VOID //GOOD

	/*
 	* @brief Prints the dictionary to stdout in format k1:v1 k2:v2 ... kn:vn \n
 	* 
 	* @param D The dictionary to print
 	
 	
 	apparently this .h comment is wrong. should be just the printer from list
 	*/
 	
  	int count=0;
	if(!D){	
		//return false;
		//return NULL;
		return;
	}
	else
	{
		while(count< D->slots)
		{
			printList(D->hash_table[count]);
			count+=1;
		}
	}
	//return;
 	
}




void getAuthorWithMostSongs(Dictionary *D) { //GOOOD

	if(!D){	
		//return false;
		//return NULL; its void!
		return;
	}
	//so basically, 2 arrays, 1 make sure only unqiue uniq_authors
	//second one should be the counts for each one
	
	char *uniq_authors[D->size];
	
    	int num_songs[D->size];
	//then iterate through, find top occurences, and print//THERE CAN BE MULTIPLE TOP authors. so have to find the top value, then search array for that value , and add to a new array of the top authors
    	int num_uniq=0;
    	
	int counter=0;
	while(counter<D->size) {
	    	uniq_authors[counter] =NULL;
	    	counter+=1;
	}
	
	counter=0;
	while(counter <D->size){
	    	num_songs[counter]= 0;
	    	counter+=1;
	}
	counter=0;
	//now array ready. fill

    
    	for(int i=0;i<D->slots;i++){
    	
        	ListPtr this_list;
        	
        	this_list =D->hash_table[i];
        	
        	for(int x=0;x<lengthList(this_list);x++){ //now go through the chain
        	
        		int found_author =0;
            		KVPair *this_pair=(KVPair *)getList(this_list , x);
            		
            		char *author=(char *)this_pair->value;  
            		
            		//now have to check if the author already been added.
            		//I only want the unique authors so if its found then reset
            		//if not then add him in
            
		    	for(int y =0;y<num_uniq;y++){
		    		int res = strcmp(uniq_authors[y], author);
		        	if( res== 0 ){
		            		num_songs[y]+=1;
		            		found_author= 1;
		            		
		            		
		            		break;
		        	}
		        	
		    	}
			//add author in if not found (=0)
		    	if(!found_author){
		        	uniq_authors[ num_uniq]= author;
		        	num_songs[ num_uniq ] = 1;
		        	num_uniq+=1;
		    	}
        	}
    	}
	//Apparently needd to use dict. just gonna use my array to fill//WRONG//FIXED
	
    
    	Dictionary *authors_names=dictionary_create(D->slots, NULL );//slots need to be 100!!
    	
    	Dictionary *author_Cot =dictionary_create(D->slots , NULL );

    	for(int i= 0;i< num_uniq;i++){
    	
        	KVPair *new_pair =malloc(sizeof(KVPair));
        	//now give pair vals from the array
        	new_pair->key =uniq_authors[i];
        	new_pair->value=NULL;
        	
        	
        	dictionary_insert(authors_names,new_pair);//insert//GOOD

        	KVPair *new_Cpair =malloc( sizeof( KVPair ) );
        	int *c =malloc(sizeof( int ));
        	
        	*c= num_songs[i];
        	
        	new_Cpair->key=uniq_authors[i];
        	new_Cpair->value =c;//number 
        	
        	dictionary_insert(author_Cot,new_Cpair);
    	}
    	
    	//now just find top numnber of songs
    	//iterate through find what authors are matching it and print 
    	//should be this format: 
    	//Ed Sheeran: 2 song(s)
	//frankie laine: 2 song(s)
    	
    	int top_num;
    	
    	
    	top_num =0;
    	
    	for(int i=0;i<num_uniq;i++)
    	{
        	if (num_songs[i]>top_num)
        	{
            		top_num =num_songs[i];
        	}
    	}

	for (int i =num_uniq-1;i>=0;i--)
	{
	    	if (num_songs[i] ==top_num){
			printf("%s: %d song(s)\n",uniq_authors[i],top_num );
	    	}
	}

    	dictionary_destroy(author_Cot);
    	dictionary_destroy(authors_names);
}


void getMostFrequentWords(Dictionary *D) {


	if(!D){	
		//return false;
		//return NULL; its void!
		return;
	}

    	Dictionary *og_dict =dictionary_create(D->slots , NULL);

    	// first fill dict with words
    	
    	for(int i=0; i< D->slots;i++)
    	{
        	ListPtr this_list= D->hash_table[i];
        	
        	for(int x=0;x < lengthList(this_list);x++){
        	
            		KVPair *this_pair=(KVPair *)getList( this_list,x);
            		char *songtitle =my_strdup( (char *)this_pair->key );
            		
            		
            		char *currentword =strtok( songtitle, " .");//()??

            		while(currentword!=NULL)
            		{
                		if(!dictionary_find(og_dict, currentword) ){
                    			int *count=(int *)malloc(sizeof(int));
                    			*count =0;
                    			
                    			KVPair *next_pair=(KVPair *)malloc(sizeof(KVPair));
                    			next_pair->key=my_strdup(currentword);
                    			next_pair->value =count;
                    			//everythirng set??//error//FIXED
                    			dictionary_insert(og_dict,next_pair);
                		}
                		
                		currentword=strtok(NULL," .");
            		}
            		
            		free(songtitle);
        	}
    	}

    	// now need to update how many words are occuring
    
    	for(int i=0;i<D->slots;i++){
    	
        	ListPtr this_list=D->hash_table[i];
        	
        	for(int x=0; x<lengthList(this_list) ; x++){
        	
            		KVPair *this_pair= (KVPair *)getList(this_list,x);
            		char *songtitle= my_strdup( (char *)this_pair->key);
            		char *currentword=strtok(songtitle," .");

            		while (currentword != NULL) {
                		KVPair *next_pair=dictionary_find(og_dict, currentword);
                		if (next_pair){
                    			int *count =(int *)next_pair->value;
                    			
                    			(*count)+=1;
                		}
                		currentword = strtok(NULL, " .");
            		}
            		free(songtitle);
        	}
    	}
    
    	//ok so now i need to find the final counts of the words
    
    	int top_count=0;
    	
    	
    	for(int i=0;i<og_dict->slots;i++)
    	{
        	ListPtr this_list=og_dict->hash_table[i];
        	
        	for(int x=0;x <lengthList(this_list); x++){
        	
            		KVPair *this_pair=(KVPair *)getList( this_list,x );
            		
            		int counter= *(int *)this_pair->value;
            		if(counter>top_count)
            		{
                		top_count =counter;
            		}
        	}
    	}
    	
	//ok so I have everything I need now, 
	
	//maybe make a dict, checking the top_count, fill then print
	//print inside//ERRORR//FIXED
	
    	Dictionary *final_words =dictionary_create(D->slots, NULL);
    	
    	for(int i=0;i<og_dict->slots;i++){
    	
        	ListPtr this_list = og_dict->hash_table[i];
        	
        	for(int x=0;x<lengthList(this_list );x++)
        	{
        	
            		KVPair *this_pair= (KVPair *)getList(this_list,x );
            		
            		int count= *(int *)this_pair->value;
            		if(count==top_count){
            		
                		KVPair *next_pair= (KVPair *)malloc(sizeof(KVPair));
                		next_pair->key =my_strdup( (char *)this_pair->key);
                		next_pair->value= this_pair->value;
                		dictionary_insert( final_words,next_pair);
            		}
        	}
    	}

    	//now just print the final dict. should be this format:
	//mohabbat: 1 occurrence(s)

    	for(int i=0;i<final_words->slots;i++){
    	
        	ListPtr this_list=final_words->hash_table[i];
        	for(int x =0; x<lengthList(this_list); x++){
        	
            		KVPair *this_pair= (KVPair *)getList(this_list, x);
            		printf("%s: %d occurrence(s)\n",(char *)this_pair->key,*(int *)this_pair->value);
        	}
    	}
    	
    	//return;
}



