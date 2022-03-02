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
	struct item item;
	struct item *itemptr;
	struct mq_attr mq_attr;
	int n;
	char* bufptr;
	char* arr3;
	int buflen;
	item.start = atoi(argv[3]);
	item.width = atoi(argv[2]);
	item.cnt = atoi(argv[1]);
	mq = mq_open(MQNAME, O_RDWR);
	if (mq == -1) {
		perror("can not open msg queue\n");
		exit(1);
	}
	printf("mq opened, mq id = %d\n", (int) mq);
	int i = 0;

	while (i < 1) {
		item.id = i;
		strcpy(item.astr, "this string is sample data\n");
		
		n = mq_send(mq, (char *) &item, sizeof(struct item), 0);

		if (n == -1) {
			perror("mq_send failed\n");
			exit(1);
		}

		printf("mq_send success, item size = %d\n",
		       (int) sizeof(struct item));
		printf("item->id   = %d\n", item.id);
		printf("item->astr = %s\n", item.astr);
		printf("item->count = %d\n", item.cnt);

		printf("\n");
		i++;
		item.cnt++;
		sleep(1);
	}
	mq2 = mq_open(MQNAME, O_RDWR | O_CREAT, 0666, NULL);
	if (mq2 == -1) {
		perror("can not create msg 2queue\n");
		exit(1);
	}
	printf("mq2 created, mq id = %d\n", (int) mq2);

	mq_getattr(mq2, &mq_attr);
	printf("mq2 maximum msgsize = %d\n", (int) mq_attr.mq_msgsize);

	/* allocate large enough space for the buffer to store 
        an incoming message */
        buflen = mq_attr.mq_msgsize;
	bufptr = (char *) malloc(buflen);
	while(1){
		n = mq_receive(mq2, (char *) bufptr, buflen, NULL);
		if (n == -1) {
			perror("mq2_receive failed\n");
			exit(1);
		}

		printf("mq2_receive success, message size = %d\n", n);

		itemptr = (struct item *) bufptr;
		const int s = itemptr->cnt;
		arr3 = itemptr->astr;
		printf("received item->cnt = %d\n", itemptr->cnt);
		printf("received item->start = %d\n", itemptr->start);
		printf("received item->width = %d\n", itemptr->width);
		printf("received item->str = %s\n", itemptr->astr);
		
		for(int i = 0; i < s; i++){
			printf("(%d, %d) = %c\n", itemptr->start + (i * itemptr->width), itemptr->start + ((i+1) * itemptr->width),arr3[i]);
		}
		printf("\n");
	}

	mq_close(mq);
	return 0;
}