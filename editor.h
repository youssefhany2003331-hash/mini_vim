#ifndef EDITOR_H         //لو مش متعرّف قبل كده EDITOR_H//
#define EDITOR_H         //عرّف EDITOR_H//

#include <stddef.h>    //بتخزن احجام واعداد غير سالبة زي عددالحروف او حجم مساحة الذاكرةح"size_t"دي مكتبة بتوفر نوع بيانات //
#include <stdio.h>
#include "vim_io.h"
#include "buffer.h"
// typedef struct          //" Line"ع   //عملنا نوع بيانات جديد
// {
//     char *data;           //مكان تخزين حروف//
//     size_t length;        //عدد الحروف المستخدمة//
//     size_t capacity;       //لمساحة المحجوزة في الذاكرة//
// } Line;

typedef enum              //هنا بنعمل نوع بيانات اسمه"EditorMode"//
{
    NORMAL_MODE,         //للتحرك والحذف//
    INSERT_MODE,         //إضافة الكلام//
    COMMAND_MODE         //لكتابة أوامر//
} EditorMode;
void edit(Buffer* buff,const char *file_name);
// typedef struct
// {
//     Line *lines;
//     size_t line_count;
//     size_t line_capacity;

//     size_t cursor_line;
//     size_t cursor_col;

//     EditorMode mode;

//     int modified;
//     char *filename;

// } Editor;

#endif