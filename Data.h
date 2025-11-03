typedef struct Symbol
{
	char* mSym;
};

typedef union _DataNode_Value
{
	int intVal;
	float floatVal;
	void* dataArray;
	int* object;
	char* string;
} DataNode_Value;

typedef enum _DataNode_Type
{
	INT_VALUE = 0,
	FLOAT_VALUE = 1,
	VAR = 2,
	FUNC = 3,
	OBJECT = 4,
	SYMBOL = 5,
	EMPTY = 6,
	IFDEF = 7,
	ELSE = 8,
	ENDIF = 9,
	ARRAY = 16,
	COMMAND = 17,
	STRING_VALUE = 18,
	OBJECT_PROP_REF = 19,
	GLOB = 20,
	DEFINE = 32,
	INCLUDE = 33,
	MERGE = 34,
	IFNDEF = 35,
	AUTORUN = 36,
	UNDEF = 37
} DataNode_Type;

typedef struct _DataNode
{
	DataNode_Value value;
	DataNode_Type type;
} DataNode;

typedef struct _DataNodes
{
	DataNode n[1];
} DataNodes;

typedef struct _DataArray
{
	DataNodes* mNodes;
	Symbol mFile;
	short mNodeCount;
	short mRefCount;
	short mLine;
	short mUnknown;
} DataArray;