#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
int globalMatchOccured = 0; //Tracks if any match occured, this is used for query output
char lastSymbol[10] = ""; //Stores last valid symbol, when orderBook is empty
//order struct = represents single order in stock system
typedef struct Order { //represents single stock order
	int id; //linked list stores data needed for the code
	char symbol[10];
	char type[5];
	float price;
	int quantity;
	int timestamp;
	int ttl;
	struct Order* next;
} Order;

//global pointer to the top of the linked list
Order* orderBook = NULL;

//counts and saves what symbols are used
char usedSymbols[5][10];
int usedCount=0;

//uppercase = converts string to uppercase so no issues with lowercase
void toUpperCase(char* str)
{
	for(int i = 0;str[i];i++)
	{
		str[i] = toupper(str[i]); // converts each character to uppercase
	}
}

//validation = check if symbol is one of the allowed stock symbols
int isValidSymbol(char* symbol)
{
	return(strcmp(symbol,"AAPL") == 0 || strcmp(symbol,"MSFT") == 0 || strcmp(symbol,"GOOGL") == 0 || strcmp(symbol,"AMZN") == 0 || strcmp(symbol,"TSLA") == 0);
}
// check if order type is valid with buy or sell only 
int isValidType(char* type)
{
	return(strcmp(type,"BUY") == 0 || strcmp(type,"SELL") == 0);
}

//functions that help 
//checks if the order ID already exsists (no duplications)
int idExists(int id)
{
	Order* temp = orderBook;
	while(temp != NULL)
	{
		if(temp->id == id)
			return 1;  // found duplicate ID
		temp = temp->next;
	}
	return 0; // ID does not exist 
}

//find & return pointer to order with given ID, used for modify & cancel 
Order* findOrder(int id)
{
	Order* temp = orderBook;
	while(temp != NULL)
	{
		if(temp->id == id)
			return temp; // return pointer if it is found
		temp = temp->next;
	}
	return NULL; // when it is not found
}

//creates order = allocates memory and initializes a new order struct
Order* createOrder(int id,char* symbol,char* type,float price,int qty,int time,int ttl)
{
	Order* newOrder = (Order*)malloc(sizeof(Order)); //allocate memory for new order
	//checking for failure of allocation
	if(!newOrder)
	{
		printf("Memory allocation failed\n");
		exit(1); //exit program if malloc fails
	}
	//Assigning all value 
	newOrder->id = id;
	strcpy(newOrder->symbol,symbol);
	strcpy(newOrder->type,type);
	newOrder->price = price;
	newOrder->quantity = qty;
	newOrder->timestamp = time;
	newOrder->ttl = ttl;
	
	newOrder->next = NULL; //initialize next pointer
	return newOrder;
}

//Add order = insert new order at the front of the linked list
void addOrder(Order* newOrder)
{
	if(orderBook == NULL)
	{
		orderBook = newOrder;
		return;
	}
	Order* temp = orderBook;
	while(temp->next != NULL)
	{
		temp = temp->next;
	}
	temp->next = newOrder;
}

//Remove order = remove order by ID and free memory 
void removeOrder(int id)
{
	Order* temp = orderBook; //current node
	Order* prev = NULL; //previous node
	while(temp != NULL)
	{
		if(temp->id == id)
		{
			if(prev == NULL) //if removing the top
				orderBook = temp->next;
			else
				prev->next = temp->next;
			
			free(temp); //no memory leak
			return;
		}
		prev = temp;
		temp = temp->next;
		
	}
}

//remove expired = remove all orders whose TTL is expired
//with currentTime >= timestamp + ttl
void removeExpired(int currentTime)
{
	Order* temp = orderBook;
	Order* prev = NULL;
	while(temp != NULL)
	{
		//checking expiration conditions
		if(currentTime >= temp->timestamp + temp->ttl)
		{
			printf("Order id-%d expired\n",temp->id);
			//remove node from linked list
			if(prev == NULL)
				orderBook = temp->next;
			else 
				prev->next = temp->next;
			
			Order* toDelete = temp;
			temp = temp->next;
			
			free(toDelete); // frees the memory
		}
		else {
			prev = temp;
			temp = temp->next;
		}
	}
}

//matching = buy orders with best sell orders
// same symbol,sell pr <= buy pr,lowest sell first,early time comes first
void matchOrders()
{
	int matchFound = 0;
	Order* buy = orderBook;
	while(buy != NULL)
	{
		if(strcmp(buy->type,"BUY") == 0) //only attempt matching buy orders
		{

			
			//find best sell match

			while(buy->quantity > 0)
			{
				Order* sell = orderBook;
				Order* bestSell = NULL;
				while(sell != NULL)
				{
					if(strcmp(sell->type,"SELL") == 0 && strcmp(sell->symbol, buy->symbol) == 0 && sell->price <= buy->price)
					{
					//choose the lowest price to sell, a tie would result in earlier timestamp winning
						if(bestSell == NULL || sell->price < bestSell->price || (sell->price == bestSell->price && sell->timestamp < bestSell->timestamp))
						{
							bestSell = sell;
						}
					}
					sell = sell->next;
				}
			// if a valid match is found
				if(bestSell != NULL)
				{
				//partial match
					int qty = (buy->quantity < bestSell->quantity)? buy->quantity : bestSell->quantity;
					printf("Matched order id-%d, order id-%d, quantity: %d\n",buy->id,bestSell->id,qty);
					matchFound = 1;
					globalMatchOccured = 1;
				//reduce quantities
					buy->quantity -= qty;
					bestSell->quantity -= qty;
				
				//remove sell if fully used
					if(bestSell->quantity == 0)
						removeOrder(bestSell->id);
				//remove buy if fully used
					if(buy->quantity == 0)
					{
						int id = buy->id;
						// moves pointer before deleting
						removeOrder(id);
						break;
					}
				}
				else
				{
					break;
				}
			}
			
		}
		buy = buy->next; 

	}
}
//Query = displays all pending orders grouped by stock symbol
void query(int time)
{
	char printed[100][10];
	int printedCount = 0;
	
	Order* temp = orderBook;
		// BUY orders
	while(temp != NULL)
	{
		int alreadyPrinted = 0;
		
		//check if symbol already printed
		for(int i = 0;i<printedCount;i++)
		{
			if(strcmp(printed[i],temp->symbol) == 0)
			{
				alreadyPrinted = 1;
				break;
			}
		}
		if(!alreadyPrinted)
		{
			//mark as printed
			strcpy(printed[printedCount++],temp->symbol);
			char currentSymbol[10];
			strcpy(currentSymbol,temp->symbol);
			printf("%s: pending BUY orders: ",temp->symbol);
			
			//BUY orders
			Order* t2 = orderBook;
			int foundBuy = 0;
			
			while(t2 != NULL)
			{
				if(strcmp(t2->symbol, currentSymbol) == 0 && strcmp(t2->type,"BUY") == 0)
			    {
					printf(" (id=%d, qty=%d) ",t2->id,t2->quantity);
					foundBuy = 1;
			    }
			t2 = t2->next;
		}
		if (!foundBuy)
			printf("none");
		printf(", pending SELL orders: ");
		
		t2 = orderBook;
		int foundSell = 0;
		
		//Sell orders
		while(t2 != NULL)
		{
			if(strcmp(t2->symbol,currentSymbol) == 0 && strcmp(t2->type,"SELL") == 0)
			{
				printf(" (id=%d, qty=%d) ",t2->id,t2->quantity);
				foundSell = 1;
			}
			t2 = t2->next;
		}
		if (!foundSell)
			printf("none");
			
		printf("\n");
		}
	    temp = temp->next;
	}
	//empty case
	for(int i =0; i< usedCount;i++)
	{
		int alreadyPrinted = 0;
		for(int j=0; j<printedCount;j++)
		{
			if(strcmp(usedSymbols[i],printed[j]) == 0)
			{
				alreadyPrinted = 1;
				break;
			}
		}
		if(!alreadyPrinted)
		{
			printf("%s:pending BUY orders: none, pending SELL orders: none\n", usedSymbols[i]);
		}
	}
 
}
//symbol used function to see if symbol is already stored before
int symbolAlreadyUsed(char symbol[])
{
	for(int i= 0; i<usedCount; i++)
	{
		if(strcmp(usedSymbols[i], symbol)== 0)
		{
			return 1;
		}
	}
	return 0;
}
//main
int main()
{
	FILE* file = fopen("input.txt","r");  //open input file
	if(!file)
	{
		printf("Error opening file\n");
		return 1;
	}
	char line[256]; //buffer to store each line
	
	//reading file line by line
	while(fgets(line,sizeof(line),file))
	{
		if(line[0] == '\n')
			continue;
		char command[10];
		sscanf(line,"%s",command); //extract command type
		//add
		if(strcmp(command,"ADD") == 0)
		{
			int id,qty,time,ttl;
			float price;
			char symbol[10],type[10];
			
			//input line error finding
			if(sscanf(line, "ADD id=%d %s %s pr=%f qty=%d time=%d ttl=%d", &id, symbol, type, &price, &qty, &time, &ttl) != 7)
			{
				printf("Error: Invalid command at %s",line);
				continue;
			}
			if(time<0)
			{
				printf("Error: Invalid command at %s",line);
				continue;
			}
			//handling input lowercase 
			toUpperCase(symbol);
			toUpperCase(type);
			
			//validate fields 
			if(!isValidSymbol(symbol) || !isValidType(type) || price <= 0 || qty <= 0 || ttl < 0 || idExists(id))
			{
				printf("Error: Invalid command at %s",line);
				continue;
			}
			strcpy(lastSymbol,symbol);
			removeExpired(time); //remove expired orders first
			Order* newOrder = createOrder(id,symbol,type,price,qty,time,ttl);
			addOrder(newOrder); //add to system
			
			if(!symbolAlreadyUsed(symbol))
			{
				strcpy(usedSymbols[usedCount],symbol);
				usedCount++;
			}
			
			matchOrders();    //attempts matching straight away 
			
		}
		//cancel 
		else if(strcmp(command,"CANCEL") == 0)
		{
			int id, time;
			if(sscanf(line,"CANCEL id=%d time=%d",&id,&time) != 2)
			{
				printf("Error: Invalid command at %s",line);
				continue;
			}
			if(time<0)
			{
				printf("Error: Invalid command at %s",line);
				continue;
			}
			removeExpired(time);
			
			//Ensure order exists before removing
			if(!idExists(id))
			{
				printf("Error: Invalid command at %s",line);
				continue;
			}
			
			removeOrder(id);
		}
		//modify
		else if(strcmp(command,"MODIFY") == 0)
		{
			int id,qty,time;
			float price;
			
			if(sscanf(line,"MODIFY id=%d pr=%f qty=%d time=%d",&id,&price,&qty,&time) != 4 || price <= 0 || qty <= 0)
			{
				printf("Error: Invalid command at %s",line);
				continue;
			}
			if(time<0)
			{
				printf("Error: Invalid command at %s",line);
				continue;
			}
			removeExpired(time);
			
			Order* target = findOrder(id);
			
			//Ensure order exists
			if(target == NULL)
			{
				printf("Error: Invalid command at %s",line);
				continue;
			}
			
			//update values
			target->price = price;
			target->quantity = qty;
			target->timestamp = time;
			
			matchOrders();   // re-run matching 
		}
		
		//query 
		else if(strcmp(command,"QUERY") == 0)
		{
			int time;
			if(sscanf(line,"QUERY time=%d",&time) != 1)
			{
				printf("Error: Invalid command at %s",line);
				continue;
			}
			if(time<0)
			{
				printf("Error: Invalid command at %s",line);
				continue;
			}
			removeExpired(time);
			
			//print only when no matches and orders are still there
			if(!globalMatchOccured && orderBook != NULL)
			{
				printf("No matches found.\n");
			}
			query(time);
		}
		// invalid
		else 
		{
			printf("Error: Invalid command at %s",line);
		}
	}
	fclose(file); //close file after reading
	//free all remaining orders before exiting (prevent memory leaks)
	while(orderBook != NULL)
	{
		Order* temp = orderBook;
		orderBook = orderBook->next;
		free(temp);
	}
	return 0;
}
