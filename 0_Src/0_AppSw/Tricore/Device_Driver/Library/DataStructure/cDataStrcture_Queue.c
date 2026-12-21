/*
 * cDataStrcture_Queue.c
 *
 *  Created on: 2020. 6. 9.
 *      Author: Daniel.Do
 */

#include "cDataStrcture_Queue.h"

///////////////////////////////////////////////////////////////////////////////////////
// VARIABLE DEFINE
///////////////////////////////////////////////////////////////////////////////////////
LinkedList g_lstQue_WifiBuffer;
//-----------------------------------------------------------------------------------------------//
// INTERNAL FUNCTION DECLATATION(Help Function)
//-----------------------------------------------------------------------------------------------//

Node_t*		CreateNode(LinkedList* pList);
void		ResetNode(enListType enType, Node_t* pNode);
void		PutData(enListType enType, void* pDes, void* Sor);
bool		CheckPrev(LinkedList* pList, int nIndex);
void		InsertData(enListType enType, Node_t* Des, void* Data);
void		DeleteNode(LinkedList* pList, Node_t* pNode);

int			Push_front(LinkedList* pList, void* vpData);
int			Push_back(LinkedList* pList, void* vpData);
void		Pop_back(LinkedList* pList, void* pResult);
void		Pop_front(LinkedList* pList, void* pResult);

// About free buffer
void		PutFreeBufferNode(LinkedList* pList, Node_t* pNode);		// Buffer는 Linked List / FIFO 으로 관리
Node_t*		GetFreeBufferNode(LinkedList* pList);

//-----------------------------------------------------------------------------------------------//
// FUNCTION DEFINE
//-----------------------------------------------------------------------------------------------//
int			Push(LinkedList* pList, void* vpData)
{
	int nResult;

	switch (pList->stpSetting->enListType)
	{
	case EN_LIST_TYPE_STACK:
		nResult = Push_front(pList, vpData);
		break;

	case EN_LIST_TYPE_QUEUE:
		nResult = Push_back(pList, vpData);
		break;

	default:
		return -1;
		break;
	}

	return nResult;
}

void		Pop(LinkedList* pList, void* pResult)
{
	switch (pList->stpSetting->enListType)
	{
	case EN_LIST_TYPE_STACK:
		Pop_front(pList, pResult);
		break;

	case EN_LIST_TYPE_QUEUE:
		Pop_front(pList, pResult);
		break;

	default:
		break;
	}
}


void	ResetNode(enListType enType, Node_t* pNode)
{

	switch (enType)
	{
	case EN_DATA_TYPE_TASK_NODE:

		(pNode)->nValue = 0;
		(pNode)->Next = 0;
		(pNode)->Prev = 0;
		((Node_Data_t*)pNode->stData)->nID = 0;
		((Node_Data_t*)pNode->stData)->nTimeOut = 0;
		strcpy(((Node_Data_t*)pNode->stData)->strTaskName,"\n");
		break;
	case EN_DATA_TYPE_LOG_BUFFER:
		((Node_t*)pNode)->nValue = 0;
		((Node_t*)pNode)->Next = 0;
		((Node_t*)pNode)->Prev = 0;
		((Node_Data_Log_t*)pNode->stData)->nDevType = 0;
		((Node_Data_Log_t*)pNode->stData)->nLevel = 0;
		strcpy(((Node_Data_Log_t*)pNode->stData)->strTime, "\n");
		strcpy(((Node_Data_Log_t*)pNode->stData)->strContent, "\n");
		break;
	case EN_DATA_TYPE_STRING_BUFFER:
		((Node_t*)pNode)->nValue = 0;
		((Node_t*)pNode)->Next = 0;
		((Node_t*)pNode)->Prev = 0;
		strcpy(((Node_Data_String_t*)pNode->stData)->strData, "\n");
		break;
	default:
		break;
	}
}

void		PutFreeBufferNode(LinkedList* pList, Node_t* pNode)
{
	if (pList->stpFreeBuffer == 0)
	{
		pList->stpFreeBuffer = CreateNode(pList);
		pList->stpFreeBuffer = pNode;
	}
	else
	{
		pNode->Next = pList->stpFreeBuffer;
		pList->stpFreeBuffer = pNode;
	}

	(*pList->nFreeBufferCnt)++;
}

Node_t* GetFreeBufferNode(LinkedList* pList)
{
	Node_t* tmpNode = 0;

	if (pList->stpFreeBuffer == 0)
	{
		return 0;
	}
	else
	{
		tmpNode = pList->stpFreeBuffer;
		pList->stpFreeBuffer = pList->stpFreeBuffer->Next;
	}

	(*pList->nFreeBufferCnt)--;

	return tmpNode;
}


bool CheckPrev(LinkedList* pList, int nIndex)
{
	if (((*pList->nListCnt)) - 1 < nIndex)
	{
		return false;
	}

	if (nIndex < 0)
	{
		return false;
	}

	if ((*pList->nListCnt) == 0 && nIndex != 0)
	{
		return false;
	}

	return true;
}

Node_t* CreateNode(LinkedList* pList)
{
	Node_t* new_node;

	if (pList->stpSetting->bIsUseFreeBuffer == true)
	{
		if ((*pList->nFreeBufferCnt) == 0)
		{
			new_node = (Node_t*)malloc(sizeof(Node_t));

			switch ((pList->stpSetting->enDataType))
			{
			case EN_DATA_TYPE_TASK_NODE:
				new_node->stData = (Node_Data_t*)malloc(sizeof(Node_Data_t));
				break;

			case EN_DATA_TYPE_LOG_BUFFER:
				new_node->stData = (Node_Data_Log_t*)malloc(sizeof(Node_Data_Log_t));
				break;

			case EN_DATA_TYPE_STRING_BUFFER:
				new_node->stData = (Node_Data_String_t*)malloc(sizeof(Node_Data_String_t));
				break;

			default:
				break;
			}
		}
		else
		{
			new_node = GetFreeBufferNode(pList);
		}
	}
	else
	{
		new_node = (Node_t*)malloc(sizeof(Node_t));

		switch ((pList->stpSetting->enDataType))
		{
		case EN_DATA_TYPE_TASK_NODE:
			new_node->stData = (Node_Data_t*)malloc(sizeof(Node_Data_t));
			break;

		case EN_DATA_TYPE_LOG_BUFFER:
			new_node->stData = (Node_Data_Log_t*)malloc(sizeof(Node_Data_Log_t));
			break;

		case EN_DATA_TYPE_STRING_BUFFER:
			new_node->stData = (Node_Data_String_t*)malloc(sizeof(Node_Data_String_t));
			break;

		default:
			break;
		}
	}

	ResetNode(pList->stpSetting->enDataType, new_node);

	return new_node;
}

void DeleteNode(LinkedList* pList, Node_t* pNode)
{
	if (pList->stpSetting->bIsUseFreeBuffer == true)
	{
		if (pList->stpSetting->nFreeBufferSize <= *pList->nFreeBufferCnt)
		{
			free(pNode->stData);
			free(pNode);
		}
		else
		{
			PutFreeBufferNode(pList, pNode);
		}
	}
	else
	{
		free(pNode->stData);
		free(pNode);
	}
}

void	PutData(enListType enType, void* pDes, void* Sor)
{
	int n;

	switch (enType)
	{
	case EN_DATA_TYPE_TASK_NODE:
		((Node_Data_t*)pDes)->nID = (((Node_Data_t*)Sor)->nID);
		((Node_Data_t*)pDes)->nTimeOut = ((Node_Data_t*)Sor)->nTimeOut;
		strcpy(((Node_Data_t*)pDes)->strTaskName, ((Node_Data_t*)Sor)->strTaskName);
		break;
	case EN_DATA_TYPE_LOG_BUFFER:
		((Node_Data_Log_t*)pDes)->nDevType = ((Node_Data_Log_t*)Sor)->nDevType;
		((Node_Data_Log_t*)pDes)->nLevel = ((Node_Data_Log_t*)Sor)->nLevel;
		strcpy(((Node_Data_Log_t*)pDes)->strContent, ((Node_Data_Log_t*)Sor)->strContent);
		strcpy(((Node_Data_Log_t*)pDes)->strTime, ((Node_Data_Log_t*)Sor)->strTime);
		break;
	case EN_DATA_TYPE_STRING_BUFFER:
		strcpy(((Node_Data_String_t*)pDes)->strData, ((Node_Data_String_t*)Sor)->strData);
		break;
	default:
		break;
	}
}

void		InsertData(enListType enType, Node_t* Des, void* Data)
{
	switch (enType)
	{
	case EN_DATA_TYPE_TASK_NODE:
		((Node_Data_t*)Des->stData)->nID = ((Node_Data_t*)Data)->nID;
		((Node_Data_t*)Des->stData)->nTimeOut = ((Node_Data_t*)Data)->nTimeOut;
		strcpy(((Node_Data_t*)Des->stData)->strTaskName, ((Node_Data_t*)Data)->strTaskName);
		break;
	case EN_DATA_TYPE_LOG_BUFFER:
		((Node_Data_Log_t*)Des->stData)->nDevType = ((Node_Data_Log_t*)Data)->nDevType;
		((Node_Data_Log_t*)Des->stData)->nLevel = ((Node_Data_Log_t*)Data)->nLevel;
		strcpy(((Node_Data_Log_t*)Des->stData)->strContent, ((Node_Data_Log_t*)Data)->strContent);
		strcpy(((Node_Data_Log_t*)Des->stData)->strTime, ((Node_Data_Log_t*)Data)->strTime);
		break;
	case EN_DATA_TYPE_STRING_BUFFER:
		strcpy(((Node_Data_String_t*)Des->stData)->strData, ((Node_Data_String_t*)Data)->strData);
		break;
	default:
		break;
	}
}

void Pop_back(LinkedList* pList, void* pResult)
{
	if (pList->nListCnt == 0)
	{
		return;
	}

	Node_t* TempNode = pList->stpTail;
	Node_Data_t basicData;
	Node_Data_Log_t LogData;

	switch (pList->stpSetting->enDataType)
	{
	case EN_DATA_TYPE_TASK_NODE:
	case EN_DATA_TYPE_LOG_BUFFER:
	case EN_DATA_TYPE_STRING_BUFFER:
		GetAt(pList, GetCount(pList) - 1, pResult);
		break;

	default:
		break;
	}

	if (pList->stpTail->Prev != 0)
	{
		pList->stpTail->Prev->Next = 0;
		pList->stpTail = pList->stpTail->Prev;
	}
	else
	{
		pList->stpHead = 0;
		pList->stpTail = 0;
	}

	DeleteNode(pList, pList->stpTail);

	(*pList->nListCnt)--;
}

void Pop_front(LinkedList* pList, void* pResult)
{
	if ((*pList->nListCnt) == 0)
	{
		return;
	}

	Node_t* TempNode = pList->stpHead;
	Node_Data_t basicData;
	Node_Data_Log_t LogData;

	switch (pList->stpSetting->enDataType)
	{
	case EN_DATA_TYPE_TASK_NODE:
	case EN_DATA_TYPE_LOG_BUFFER:
	case EN_DATA_TYPE_STRING_BUFFER:
		GetAt(pList, 0, pResult);
		break;

	default:
		break;
	}

	if (pList->stpHead->Next != 0)
	{
		pList->stpHead->Next->Prev = 0;
		pList->stpHead = pList->stpHead->Next;
	}
	else
	{
		pList->stpHead = 0;
		pList->stpTail = 0;
	}

	DeleteNode(pList, TempNode);

	(*pList->nListCnt)--;
}

void InitDoublyLinkedList(LinkedList* pList, enListType enListType, enDataType enDataType, int nDataStringSize, bool nIsUseFreeBuffer, int nFreeBufferSize)
{
	// Check duplicate execution.
	if (pList->stpSetting != 0)
	{
		return;
	}

	// Dynamic allocation.
	pList->stpSetting = (List_Setting_t*)malloc(sizeof(List_Setting_t));
	pList->nFreeBufferCnt = (int*)malloc(sizeof(int));
	pList->nListCnt = (int*)malloc(sizeof(int));

	pList->stpHead = CreateNode(pList);
	pList->stpTail = CreateNode(pList);

	if (nIsUseFreeBuffer == true)
	{
		//pList->stpFreeBuffer = CreateNode(pList);
		*pList->nFreeBufferCnt = 0;
	}
	else
	{
		*pList->nFreeBufferCnt = 0;
	}

	// Set information.
	*pList->nListCnt = 0;
	pList->stpSetting->bIsInit = true;
	pList->stpSetting->enListType = enListType;
	pList->stpSetting->enDataType = enDataType;
	pList->stpSetting->nDataStringSize = nDataStringSize;
	pList->stpSetting->bIsUseFreeBuffer = nIsUseFreeBuffer;
	pList->stpSetting->nFreeBufferSize = nFreeBufferSize;
}

int		GetCount(LinkedList* pList)
{
	return *pList->nListCnt;
}

enListType	GetListType(LinkedList* pList)
{
	return pList->stpSetting->enDataType;
}

bool Insert(int nIndex, int nValue, bool bIsFront)
{
	//if (!CheckPrev(nIndex))
	//{
	//	return false;
	//}

	//Node_t* new_node = CreateNode();
	//Node_t* TmpNode = 0;

	//new_node->nValue = nValue;

	//if ((*g_stLinkedList.nListCnt) == 0)
	//{
	//	g_stLinkedList.stpHead->Next = new_node;
	//	g_stLinkedList.stpTail->Prev = new_node;
	//}
	//else if (nIndex == 0)
	//{
	//	Push_front(nValue);
	//}
	//else if (nIndex == (*g_stLinkedList.nListCnt))
	//{
	//	Push_back(nValue);
	//}
	//else
	//{
	//	TmpNode = GetAt(nIndex);

	//	if (bIsFront && nIndex != 0)
	//	{
	//		TmpNode->Prev->Next = new_node;
	//		new_node->Next = TmpNode;
	//		TmpNode->Prev = new_node;
	//	}
	//	else
	//	{
	//		TmpNode->Next->Prev = new_node;
	//		new_node->Prev = TmpNode;
	//		TmpNode->Next = new_node;
	//	}
	//}

	//(*g_stLinkedList.nListCnt)++;

	return true;

}

int Push_front(LinkedList* pList, void* vpData)
{
	Node_t* new_node = CreateNode(pList);

	InsertData(pList->stpSetting->enDataType, new_node, vpData);


	if ((*pList->nListCnt) == 0) {
		pList->stpHead = new_node;
		pList->stpTail = new_node;
	}
	else {
		new_node->Next = pList->stpHead;
		pList->stpHead->Prev = new_node;
		pList->stpHead = new_node;
	}

	return ++(*pList->nListCnt);
}

int	Push_back(LinkedList* pList, void* vpData)
{
	Node_t* new_node = CreateNode(pList);

	InsertData(pList->stpSetting->enDataType, new_node, vpData);

	if ((*pList->nListCnt) == 0) {
		pList->stpHead = new_node;
		pList->stpTail = new_node;
	}
	else {
		new_node->Prev = pList->stpTail;
		pList->stpTail->Next = new_node;
		pList->stpTail = new_node;
	}

	return ++(*pList->nListCnt);

}

bool RemoveAt(int nIndex)
{
	//if (!CheckPrev(nIndex))
	//{
	//	return false;
	//}

/*	Node_t* tmpNode = GetAt(nIndex);

	if ((*g_stLinkedList.nListCnt) == 1)
	{
		//DeleteNode(tmpNode);
	}
	else
	{
		if (tmpNode->Next == 0)
		{
			// the list is tail
			tmpNode->Prev->Next = 0;
			g_stLinkedList.stpTail = tmpNode->Prev;
		}
		else if (tmpNode->Prev == 0)
		{
			// the list is head
			tmpNode->Next->Prev = 0;
			g_stLinkedList.stpHead = tmpNode->Next;
		}
		else
		{
			// Middle
			tmpNode->Prev->Next = tmpNode->Next;
			tmpNode->Next->Prev = tmpNode->Prev;
		}

		//DeleteNode(tmpNode);
	}

	(*g_stLinkedList.nListCnt) -= 1;*/

	return true;
}

int GetAt(LinkedList* pList, int nIndex, void* pResult)
{
	if (!CheckPrev(pList, nIndex))
	{
		return false;
	}

	int n;
	int tmpIndex = nIndex;
	Node_t* TempNode;

	if (((*pList->nListCnt) / 2) < tmpIndex) // 절반 이상인 경우, Tail에서 접근하는 것이 빠름
	{
		TempNode = pList->stpTail;

		tmpIndex = (*pList->nListCnt) - (tmpIndex + 1);

		for (n = 0; n < tmpIndex; n++)
		{
			TempNode = TempNode->Prev;
		}
	}
	else
	{
		TempNode = pList->stpHead;

		for (n = 0; n < tmpIndex; n++)
		{
			TempNode = TempNode->Next;
		}
	}

	PutData(pList->stpSetting->enDataType, pResult, TempNode->stData);

	return true;
}
