#include <stdio.h>
#include <stdlib.h>
#include <mqueue.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#include "shareddefs.h"

int main(int argc, char *argv[])
{
	mqd_t mq, mq2;
	struct mq_attr mq_attr;
	struct item *itemptr;
	int n;
	char *bufptr;
	int buflen;
	const unsigned MAX_LENGTH = 256;
	int arrCnt = 0;
	int s = 0;
	int w = 0;
	int* arr;
	

	mq = mq_open(MQNAME, O_RDWR | O_CREAT, 0666, NULL);
	if (mq == -1) {
		perror("can not create msg queue\n");
		exit(1);
	}
	printf("mq created, mq id = %d\n", (int) mq);

	mq_getattr(mq, &mq_attr);
	printf("mq maximum msgsize = %d\n", (int) mq_attr.mq_msgsize);

	/* allocate large enough space for the buffer to store 
        an incoming message */
        buflen = mq_attr.mq_msgsize;
	bufptr = (char *) malloc(buflen);

	while (1) {
		n = mq_receive(mq, (char *) bufptr, buflen, NULL);
		if (n == -1) {
			perror("mq_receive failed\n");
			exit(1);
		}

		printf("mq_receive success, message size = %d\n", n);

		itemptr = (struct item *) bufptr;
		arrCnt = itemptr->cnt;
		s = itemptr->start;
		w = itemptr->width;
		arr = (int*) malloc(arrCnt*sizeof(int));
		for (int i  = 0; i < arrCnt; i++){
			arr[i] = 0;
		}
		for (int i = 1; i < argc; i++)
		{
			FILE *fp = fopen(argv[i], "r");
			if (fp == NULL)
			{
				printf("Error: could not open file %s", argv[1]);
				return 1;
			}
			char buffer[MAX_LENGTH];
			int cntt = 1;
			while (fgets(buffer, MAX_LENGTH, fp))
			{
				int num = atoi(buffer);
				if( num > s && num < (s + (w * arrCnt))){
					int a = s;
					int isVisited = 0;
					while (cntt <= arrCnt){
						if(num < a + (cntt * w) && (!isVisited)){
							
							arr[cntt-1]++;
							
							isVisited = 1;
						} else {
							cntt++;
						}
					}
					cntt = 1;
				}
			}

			// close the file
			fclose(fp);
		}
		char strTot[] = "";
		for (int i = 0; i < arrCnt; i++){
			int num = arr[i];
  			char str[MAX_LENGTH];
  			sprintf(str, "%d", num);
			
			strcat(strTot, str);
			
		}
		printf("%s", strTot);
		strcpy(itemptr->astr, strTot);
		mq2 = mq_open(MQNAME, O_RDWR);
		n = mq_send(mq2, (char *) itemptr, sizeof(struct item), 0);
		printf("received item->id = %d\n", itemptr->id);
		printf("received item->astr = %s\n", itemptr->astr);
		printf("received item->count = %d\n", itemptr->cnt);
		printf("\n");
	}

	free(bufptr);
	mq_close(mq);
	return 0;
}