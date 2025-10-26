#include "Dictionary.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



void printSong(void *data) {
    KVPair *song_title = (KVPair *)data;
    printf("%s by %s\n", song_title->key, (char *)song_title->value);
}

char* my_strdup2(const char* str) {
    
    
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

int main(void) {

    	char thefile[256];
    	FILE *file;
    	//printf("enter the filename: ");
    	scanf("%s",thefile);

    
    
    	file=fopen(thefile,"r");
    
    	if(!file){
            	printf("cant open inputfile");
              	return -1;
    	}

    
    	Dictionary *my_dict=dictionary_create(100 , printSong);//make size 100

    
    
		    
	char author_name[256];
	char song_title[256];
	
	
	char l[256];

	while( fgets(l, sizeof(l) ,file) )
	{
	    	if( sscanf(l,"%[^,], %[^\n]" , author_name, song_title )==2 ){
	        
			KVPair *this_pair= (KVPair *)malloc(sizeof(KVPair));
			
			if(this_pair!= NULL){
		    		this_pair->key = my_strdup2(song_title);  //title needs to be the key!!!
		    		this_pair->value = my_strdup2(author_name);//good
		    		
		    	        if(!dictionary_insert( my_dict,this_pair) ){//FIXED
					free(this_pair->key);
					free(this_pair->value);
					free(this_pair);
		       		}
			}
	     	}
	}

        int flag=1;
     	int command;
      	int scaned;

    	while(flag){
    	
          	scaned =scanf("%d",&command );
        	
          	if(scaned==EOF){
            		break; // should hit here
          	}

          	switch(command){
         	
          	
			case 1:
		    		getchar(); 
		    		//printf("Enter the song title  :");
		    		fgets(song_title, sizeof(song_title), stdin);
		    		//error with newlines
		    		///trying strcspn
		    		
		    		song_title[strcspn(song_title,"\n")]=0;//for newline
		    		
		    		//printf("enter authors name : ");
		    		fgets(author_name,sizeof(author_name),stdin );
		    		
		    		author_name[strcspn(author_name,"\n")]=0;//for newline
               
		    		KVPair *this_pair=(KVPair *)malloc( sizeof( KVPair) );
		    		
		    		
		    		if(this_pair)
		    		{
		    			//set up key and val
		    			//check if insert worked!!!!!
					this_pair->key= my_strdup2(song_title);  
					this_pair->value=my_strdup2(author_name); 
					
					if(!dictionary_insert( my_dict,this_pair ))
					{
			    			free( this_pair->key );
			    			free(this_pair->value );
			    			free(this_pair);
					}
		    		}
		    		
		    		
		    		break;

            		case 2:
            			getchar();
                	   	//printf("What is the title of the song to remove?  : ");
                	  	//scanf("%s",song_title);
                	
                		fgets(song_title,sizeof(song_title) ,stdin );
				song_title[strcspn(song_title,"\n")]= 0;
                		dictionary_delete(my_dict, song_title);
                
                		break;

	    		case 3:
		    		getchar();
		    		//printf("song to update: ");
		    		fgets(song_title,sizeof(song_title),stdin );
		    		song_title[strcspn( song_title,"\n")]=0; 
		    		
		    		
		    		//printf("new author name: ");
		    		fgets(author_name,sizeof(author_name ),stdin );
		    		author_name[ strcspn(author_name,"\n")]= 0;
		    		
		    		KVPair *this_song= dictionary_find( my_dict,song_title );
		    		
		    		
		    		if(this_song){
					free(this_song->value);
					//now update new author
					this_song->value=my_strdup2(author_name);
		    		}
		    		break;




	    		case 4: 
		    		getchar();
		    		//printf("Enter song name to find: ");
		    		fgets(song_title, sizeof(song_title), stdin);
		    		song_title[strcspn(song_title,"\n")]= 0; 

		    		KVPair *found_song =dictionary_find(my_dict,song_title);
		    		if(found_song){
					printf("Found song: %s by %s\n",song_title , (char *)found_song->value );
		    		}
		    		break;



            		case 5:
                		dictionary_print(my_dict);
                		break;

            		case 6:
                		getAuthorWithMostSongs(my_dict);
                		break;

            		case 7:
                		getMostFrequentWords(my_dict);
                		break;

            		case 8://killer
            		
                		printf("Goodbye!\n");
                		//FREEE
                		dictionary_destroy(my_dict);
                		return 0;

            		default:
            		  
                		printf("Invalid choice! Please select a valid option.\n");
                		break;
        	}
    	}
 	return 0;
}
