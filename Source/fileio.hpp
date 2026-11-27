#pragma once


#include "alchemystdint.h"

#define PTR(writer) writer->
#define REF(writer) writer.

// extra level of indirection to so the line number is used,
// otherwise __LINE__ would be tokenized
#define WriteFormattedTextConcat_(a, b) a ## b
#define WriteFormattedTextConcat(a, b) WriteFormattedTextConcat_(a, b)
#define WriteFormattedText(writer, fmt, ...) \
	len = __stubs::sprintf(buf, fmt, ##__VA_ARGS__); \
	writer WriteText(len, buf, __LINE__);

#define WriteIndentation(writer, indentation) \
	for (int indenterI = 0; indenterI < (indentation); indenterI++) \
	{ \
		writer WriteText(1, "\t", __LINE__); \
	}
#define WriteFormattedTextIndented(writer, indentation, fmt, ...) \
	WriteIndentation(writer, indentation) \
	WriteFormattedText(writer, fmt, __VA_ARGS__);

#define WriteTextConst(writer, text) \
	writer WriteText(sizeof(text) - 1, text, __LINE__)

#define WriteTextNonConst(writer, text) \
	writer WriteText(astrlen(text), text, __LINE__)

#define WriteIndentedText(writer, indentation, len, text) \
	WriteIndentation(writer, indentation) \
	writer WriteText((len), (text), __LINE__);

class FileWriter
{
public:
	explicit FileWriter(const char* filepath);
#if !TARGET_WII // Neffy - Codwarriors compiler inserts calls to operator delete, which we lack
	~FileWriter();
#endif // !TARGET_WII

	int WriteText(int len, const char* text, int linenum = 0);
	int WriteTextf(int n, const char* fmt, ...);

private:
	void platformOpenFile(const char* filepath);
	void platformTruncateFile(const char* filepath);
	void platformCloseHandle();
	aint32_t platformWriteFile(const char* data, aint32_t len);
	int _handle;
};