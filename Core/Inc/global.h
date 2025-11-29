#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#define INIT				0
#define MODE1				1
#define MODE2				2
#define MODE3				3
#define MODE4				4
#define Manual_MODE			5

#define RED_GREEN			11
#define RED_YELLOW			12
#define GREEN_RED			13
#define	YELLOW_RED			14

#define EDIT_RED			21
#define EDIT_YELLOW			31
#define EDIT_GREEN			41
#define SEG7_SCAN_TIME		40

extern int status;

extern int RED;
extern int YELLOW;
extern int GREEN;
extern int t;

void update();

#endif /* INC_GLOBAL_H_ */
