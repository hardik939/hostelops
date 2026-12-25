#ifndef HOSTELOPS_H
#define HOSTELOPS_H
#include <stddef.h>
#define HO_MAX_NAME 64
#define HO_MAX_TEXT 96
typedef enum { HO_OK=0, HO_ERR_INVALID=-1, HO_ERR_NOT_FOUND=-2, HO_ERR_DUPLICATE=-3, HO_ERR_FULL=-4, HO_ERR_IO=-5, HO_ERR_MEMORY=-6 } HoStatus;
typedef enum { HO_OPEN=0, HO_IN_PROGRESS=1, HO_RESOLVED=2 } HoTicketStatus;
typedef struct { int id; char name[HO_MAX_NAME]; char branch[24]; int year; int room_id; long mess_due; long mess_paid; } Student;
typedef struct { int id; char block[16]; int capacity; } Room;
typedef struct { int id; int student_id; char category[24]; int priority; HoTicketStatus status; char title[HO_MAX_TEXT]; int created_day; } Complaint;
typedef struct { Student *students; size_t student_count, student_cap; Room *rooms; size_t room_count, room_cap; Complaint *complaints; size_t complaint_count, complaint_cap; int next_complaint_id; } Store;
void store_init(Store *s); void store_free(Store *s);
HoStatus store_add_room(Store *s,int id,const char *block,int capacity);
HoStatus store_add_student(Store *s,int id,const char *name,const char *branch,int year,long mess_due);
HoStatus store_allocate_room(Store *s,int student_id,int room_id);
HoStatus store_pay_mess(Store *s,int student_id,long amount);
HoStatus store_add_complaint(Store *s,int student_id,const char *category,int priority,const char *title,int created_day,int *out_id);
HoStatus store_resolve_complaint(Store *s,int complaint_id);
Student *store_find_student(Store *s,int id); Room *store_find_room(Store *s,int id);
int store_room_occupancy(const Store *s,int room_id);
long store_total_outstanding(const Store *s);
size_t store_open_complaints(const Store *s);
void store_sort_students_by_name(Store *s); void store_sort_students_by_dues_desc(Store *s);
Student *store_binary_search_student(Store *s,int id); /* sorts by id first */
Complaint *store_next_priority_complaint(Store *s); /* highest priority, oldest first; NULL if none open */
HoStatus store_save_csv(const Store *s,const char *path);
HoStatus store_load_csv(Store *s,const char *path);
void report_summary(const Store *s);
void report_students(const Store *s);
void report_rooms(const Store *s);
void report_complaints(const Store *s);
const char *ho_status_str(HoStatus st);
#endif
