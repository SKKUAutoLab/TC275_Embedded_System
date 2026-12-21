//-----------------------------------------------------------------------------
//  File: cDataStrcture_Queue.h
//-----------------------------------------------------------------------------
//
//  Abstract
//	 - Created on: 2020. 6. 9.
//
//	 - Data Type
//		1. Take ID
//		2. Log
//		-> When added new list type, please change there
//				a. (INTERNAL) CreateNode
//				b. (INTERNAL) PutData
//				c. (INTERNAL) ResetNode
//				d. (INTERNAL) InsertData
//
//   - List Type
//	    1. Stack
//		2. Queue
//		-> When added new list type, please change there
//				a. (EXTERNAL) Pop
//				b. (EXTERNAL) Push
//
//  Authors
//		By Daniel.Do
//
//  Revision History
//    [Ver.0.00.000][2020/6/9. by Daniel.Do] : Make it and Release
//    [Ver.0.00.000][2020/6/9. by Daniel.Do]
//		1. add new function that make and manage the free buffer
//		2. Add list type
//-----------------------------------------------------------------------------


#ifndef CDATASTRCTURE_QUEUE_H_
#define CDATASTRCTURE_QUEUE_H_

//-----------------------------------------------------------------------------------------------//
// DEFINE
//-----------------------------------------------------------------------------------------------//
/*
#include <stdio.h>
#include <stdlib.h>
*/

/*
typedef enum _boolean {
	false,
	true
} boolean;

#define true 1
#define false -1
*/

#ifndef _STDBOOL
#define _STDBOOL

#define __bool_true_false_are_defined  1

#ifndef __cplusplus

#define bool   _Bool
#define false  0
#define true   1

#endif /* __cplusplus */

#endif /* _STDBOOL */

//-----------------------------------------------------------------------------------------------//
// DEFINE _ DATA TYPE
//-----------------------------------------------------------------------------------------------//
#define DF_STR_MAX_SIZE		30

typedef struct _Node_Data
{
	int nID;
	int nTimeOut;
	char strTaskName[DF_STR_MAX_SIZE];

} Node_Data_t;

typedef struct _Node_Data_Log
{
	char  strTime[DF_STR_MAX_SIZE];
	int	  nDevType;
	int	  nLevel;
	char  strContent[DF_STR_MAX_SIZE];

} Node_Data_Log_t;

typedef struct _Node_Data_String
{
	char strData[DF_STR_MAX_SIZE];

} Node_Data_String_t;

typedef struct _Node
{
	void* stData;
	int				nValue;
	struct _Node* Next;
	struct _Node* Prev;
} Node_t;

typedef enum _enListType
{
	EN_LIST_TYPE_STACK = 0,
	EN_LIST_TYPE_QUEUE,
}enListType;

typedef enum _enDataType
{
	EN_DATA_TYPE_TASK_NODE = 0,
	EN_DATA_TYPE_LOG_BUFFER,
	EN_DATA_TYPE_STRING_BUFFER,
}enDataType;

typedef struct _List_Setting
{
	bool bIsUseFreeBuffer;
	int nFreeBufferSize;
	bool bIsInit;
	enListType enListType;
	enDataType enDataType;
	int nDataStringSize;
} List_Setting_t;

typedef struct _LinkedList
{
	Node_t* stpHead;
	Node_t* stpTail;
	Node_t* stpFreeBuffer;
	int* nListCnt;
	int* nFreeBufferCnt;
	List_Setting_t* stpSetting;

} LinkedList;

//-----------------------------------------------------------------------------------------------//
// EXTERNAL FUNCTION DECLATATION
//-----------------------------------------------------------------------------------------------//

void	InitDoublyLinkedList(LinkedList* pList,
						enListType enListType,
						enDataType enDataType,
						int nDataStringSize,
						bool bIsUseFreeBuffer,
						int nFreeBufferSize
);
int			GetCount(LinkedList* pList);
enListType	GetListType(LinkedList* pList);
int 		GetAt(LinkedList* pList, int nIndex, void* pResult);
int			Push(LinkedList* pList, void* vpData);
void		Pop(LinkedList* pList, void* pResult);

// Not completed.
bool		Insert(int nIndex, int nValue, bool bIsFront);
bool		RemoveAt(int nIndex);

#endif /* CDATASTRCTURE_QUEUE_H_ */
