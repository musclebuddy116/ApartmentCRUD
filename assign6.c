#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char firstName[32];
    char lastName[32];
    char leaseStart[16];
    char leaseEnd[16];
    int balance;
} Apartment;

typedef struct {
    char action[8];
    int aptNum;
    char lastName[32];
    char firstName[32];
} Query;

int main(void) {
    
    FILE *f;
    #define APT_FILE "apartments.dat"
    FILE *q;
    #define QUERY_FILE "queries.log"
    Apartment apt;
    Apartment old;
    Query qry;
    int aptNum;
    int sc, rc, wc, jumpVal;
    char c;

    while(!feof(stdin)) {
	printf("Enter one of the following actions or press CTRL-D to exit.\n"
    	"C - create a new apartment record\n"
    	"R - read an existing apartment record\n"
    	"U - update an existing apartment record\n"
    	"D - delete an existing apartment record\n");
    
    	char option;

	char buffer[5];
    	if(fgets(buffer, 5, stdin) == NULL)
	    break;
	
	f = fopen(APT_FILE, "rb+");
	if(f == NULL) {
	    f = fopen(APT_FILE, "wb+");
	}
	sscanf(buffer, "%c", &option);
    	if(option == EOF)
		break;
	    switch(option){
		case 'c':
		case 'C':
			scanf("%d", &aptNum);
			c = getchar();
			jumpVal = (aptNum - 1) * sizeof(Apartment);
			sc = fseek(f, jumpVal, SEEK_SET);
			rc = fread(&old, sizeof(Apartment), 1L, f);
			if(rc == 1 && strcmp(old.firstName, "") != 0) {
			    printf("ERROR: apartment already exists\n");
			    break;
			}
			
			fgets(apt.firstName, 32, stdin);
			fgets(apt.lastName, 32, stdin);
			fgets(apt.leaseStart, 32, stdin);
			fgets(apt.leaseEnd, 32, stdin);
			apt.balance = 900;
			
			apt.firstName[strlen(apt.firstName)-1] = '\0';
			apt.lastName[strlen(apt.lastName)-1] = '\0';
			apt.leaseStart[strlen(apt.leaseStart)-1] = '\0';
			apt.leaseEnd[strlen(apt.leaseEnd)-1] = '\0';
			

			sc = fseek(f, jumpVal, SEEK_SET);
			wc = fwrite(&apt, sizeof(Apartment), 1L, f);

			//EC QUERY
			q = fopen(QUERY_FILE, "ab+");
			strcpy(qry.action, "CREATE");
			qry.aptNum = aptNum;
			strcpy(qry.lastName, old.lastName);
			strcpy(qry.firstName, old.firstName);
			
			wc = fwrite(&qry, sizeof(Query), 1L, q);
			fclose(q);
			
			
			fclose(f);
			break;
		case 'r':
		case 'R':
			printf("Enter an apartment number:\n");
			scanf("%d", &aptNum);
			c = getchar();
			jumpVal = (aptNum - 1) * sizeof(Apartment);
			sc = fseek(f, jumpVal, SEEK_SET);
			rc = fread(&old, sizeof(Apartment), 1L, f);
			if(rc == 0 || (strcmp(old.firstName, "") == 0)) {
			    printf("ERROR: apartment not found\n");
			    break;
			}
			printf ("Apartment Number: %d\n"
				"Tenant Name: %s, %s\n"
				"Lease Start: %s\n"
				"Lease End: %s\n"
				"Current Balance: %d\n",
				aptNum,old.lastName,old.firstName,old.leaseStart,old.leaseEnd,old.balance);


			//EC QUERY
			q = fopen(QUERY_FILE, "ab+");
			strcpy(qry.action, "READ");
			qry.aptNum = aptNum;
			strcpy(qry.lastName, old.lastName);
			strcpy(qry.firstName, old.firstName);
			
			wc = fwrite(&qry, sizeof(Query), 1L, q);
			fclose(q);

			fclose(f);
			break;
		case 'u':
		case 'U':
			scanf("%d", &aptNum);
			c = getchar();
			jumpVal = (aptNum - 1) * sizeof(Apartment);
			sc = fseek(f, jumpVal, SEEK_SET);
			rc = fread(&old, sizeof(Apartment), 1L, f);
			if(rc == 0 || (strcmp(old.firstName, "") == 0)) {
			    printf("ERROR: apartment not found\n");
			    break;
			}

			fgets(apt.firstName, 32, stdin);
			fgets(apt.lastName, 32, stdin);
			fgets(apt.leaseStart, 32, stdin);
			fgets(apt.leaseEnd, 32, stdin);
			scanf("%d", &apt.balance);
			c = getchar();
			
			apt.firstName[strlen(apt.firstName)-1] = '\0';
			apt.lastName[strlen(apt.lastName)-1] = '\0';
			apt.leaseStart[strlen(apt.leaseStart)-1] = '\0';
			apt.leaseEnd[strlen(apt.leaseEnd)-1] = '\0';

			sc = fseek(f, jumpVal, SEEK_SET);
			wc = fwrite(&apt, sizeof(Apartment), 1L, f);


			//EC QUERY
			q = fopen(QUERY_FILE, "ab+");
			strcpy(qry.action, "UPDATE");
			qry.aptNum = aptNum;
			strcpy(qry.lastName, old.lastName);
			strcpy(qry.firstName, old.firstName);
			
			wc = fwrite(&qry, sizeof(Query), 1L, q);
			fclose(q);
			
			fclose(f);
			break;
		case 'd':
		case 'D':
			printf("Enter an apartment number:\n");
			scanf("%d", &aptNum);
			c = getchar();
			jumpVal = (aptNum - 1) * sizeof(Apartment);
			sc = fseek(f, jumpVal, SEEK_SET);
			rc = fread(&old, sizeof(Apartment), 1L, f);
			if(rc == 0 || (strcmp(old.firstName, "") == 0)) {
			    printf("ERROR: apartment not found\n");
			    break;
			}

			strcpy(apt.firstName, "");
			strcpy(apt.lastName, "");
			strcpy(apt.leaseStart, "");
			strcpy(apt.leaseEnd, "");
			apt.balance = 0;

			sc = fseek(f, jumpVal, SEEK_SET);
			wc = fwrite(&apt, sizeof(Apartment), 1L, f);

			printf("Record %d was successfully deleted.\n", aptNum);


			//EC QUERY
			q = fopen(QUERY_FILE, "ab+");
			strcpy(qry.action, "DELETE");
			qry.aptNum = aptNum;
			strcpy(qry.lastName, old.lastName);
			strcpy(qry.firstName, old.firstName);
			
			wc = fwrite(&qry, sizeof(Query), 1L, q);
			fclose(q);
			
			fclose(f);
			break;
		case 'q':
		case 'Q':
			q = fopen(QUERY_FILE, "rb");
			if(q == NULL) {
			    printf("ERROR: FILE NOT FOUND\n");
			    break;
			}
			
			while(rc = fread(&qry, sizeof(Query), 1L, q) != 0 && strcmp(qry.action, "") != 0) {
			    sc = fseek(f, (qry.aptNum - 1) * sizeof(Apartment), SEEK_SET);
			    rc = fread(&old, sizeof(Apartment), 1L, f);
			    if(rc == 0 || strcmp(old.firstName, "") == 0)
			    	strcpy(old.lastName, "");
			    printf("%s: %d; %s, %s; %s, %s\n",
			    	qry.action,qry.aptNum,qry.lastName,qry.firstName,
				old.lastName,old.firstName);
			    //sc = fseek(q, (1) * sizeof(Query), SEEK_CUR);
			}
			fclose(q);

		default:
			break;
	    }
    }
}
