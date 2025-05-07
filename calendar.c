/**

 * Programming Assignment 2
 *
 * calendar.c
 * @file This file contains the implementation of functions for
 * the calendar program that students implement.
 *
 * Author: CSE 29 Spring 2025 PA Team
 * April 2025
 */

/**
 * These are the only imports you are allowed to use.
 * Do not include any other libraries or headers.
 */

#define _GNU_SOURCE // So that you can use strcasestr
#include "calendar.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static int id_values = 0;

// Refer to calendar.h for the required behaviors 
int add_event(week_t *week, time_t start_time, time_t end_time, char *name){
    event_t *new_event = malloc(sizeof(event_t));
    new_event->next = NULL;
    new_event->start_time = start_time;
    new_event->end_time = end_time;
    char *name_ptr = malloc(strlen(name)+1);
    strcpy(name_ptr, name);
    new_event->name = name_ptr;
    
    for(int i = 0; i<7; i++){
        day_t *ptr = &week->days[i];
        if(start_time >= ptr->date && start_time < ptr->date+86400){
            event_t *day_events = ptr->events;
            if(day_events == NULL){
                ptr->events = new_event;
                ptr->num_events++;
                new_event->id = ++id_values;
                return new_event->id;
            }
            if(start_time < day_events->start_time){
                if(end_time > day_events->start_time){
                    free(new_event);
                    new_event = NULL;
                    free(name_ptr);
                    name_ptr = NULL;
                    return -1;
                }
                new_event->next = day_events;
                ptr->num_events++;
                ptr->events = new_event;
                new_event->id = ++id_values;
                return new_event->id;
            }
            while(day_events != NULL && day_events->next != NULL){
                if(day_events->start_time < start_time && day_events->next->start_time > start_time){
                    if(end_time > day_events->next->start_time || start_time < day_events->end_time){
                        free(new_event);
                        new_event = NULL;
                        free(name_ptr);
                        name_ptr = NULL;
                        return -1;
                    }
                    new_event->next = day_events->next;
                    day_events->next = new_event;
                    ptr->num_events++;
                    new_event->id = ++id_values;
                    return new_event->id;
                }
                day_events = day_events->next;
            }
            if(day_events){
                if(start_time < day_events->end_time){
                    free(new_event);
                    free(name_ptr);
                    name_ptr = NULL;
                    new_event = NULL;
                    return -1;
                }
                day_events->next = new_event;
                ptr->num_events++;
                new_event->id = ++id_values;
                return new_event->id;
            }
        }
    }
    free(new_event);
    free(name_ptr);
    name_ptr = NULL;
    new_event = NULL;
    return -1;
}

int remove_event(week_t *week, int id) {
    for(int i = 0; i<7; i++){
        event_t *day_events = week->days[i].events;
        event_t *prev_event = NULL;       
        while(day_events != NULL){
            if(id == day_events->id){
                if(prev_event == NULL){
                    event_t *temp = day_events;
                    week->days[i].events = day_events->next;
                    free(temp->name);
                    temp->name = NULL;
                    free(temp);
                    temp = NULL;
                    week->days[i].num_events--;
                    return 0;
                }
                prev_event->next = day_events->next;
                week->days[i].num_events--;
                free(day_events->name);
                day_events->name = NULL;
                free(day_events);
                day_events = NULL;
                return 0;
            }
            prev_event = day_events;
            day_events = day_events->next;
        }
    }
    return -1;
}

int search_event(week_t *week, const char *query, event_t *results[]) {
    int index = 0;
    for(int i = 0; i<7; i++){
        event_t *event_ptr = week->days[i].events;
        while(event_ptr != NULL && index < 10){
            if(event_ptr->name != NULL && strcasestr(event_ptr->name, query) != NULL){
                results[index] = event_ptr;
                index++;
            }
            event_ptr = event_ptr->next;
        }
    }
    return index;
}

event_t *find_event(week_t *week, int id){
    for(int i = 0; i < 7; i++){
        day_t *day = &week->days[i];
        event_t *event = day->events;
        while(event != NULL){
            if(event->id == id){
                return event;
            }
            event = event->next;
        }
    }
    return NULL;   
}

int reschedule_event(week_t *week, int id, time_t start_time, time_t end_time) {
    event_t *copy = find_event(week, id);
    if(copy == NULL){
        return 1;
    }
    time_t original_start = copy->start_time;
    time_t original_end = copy->end_time;
    char *copy_name = malloc(strlen(copy->name) + 1);
    strcpy(copy_name, copy->name);

    remove_event(week, id);
    id_values--;
    int add_success = add_event(week, start_time, end_time, copy_name);

    event_t *copy_t = find_event(week, add_success);

    if(copy_t == NULL || add_success == -1){
        id_values--;
        int readd = add_event(week, original_start, original_end, copy_name);
        copy = find_event(week, readd);
        copy->id = id;
        free(copy_name);
        copy_name = NULL;
        return -1;
    }

    free(copy_name);
    copy_name = NULL;
    copy_t->id = id;
    return 0;
}

int duplicate_event(week_t *week, int id, int day) {

    event_t *event_copy = find_event(week, id);
    if(event_copy == NULL){
        return -2;
    } 

    time_t st_time = combine_date_time(week->days[day].date, event_copy->start_time);
    time_t end_time = combine_date_time(week->days[day].date, event_copy->end_time);

    if(st_time == event_copy->start_time){
        return -1;
    }

    int add_success = add_event(week, st_time, end_time, event_copy->name);

    return add_success;
}

void free_week(week_t *week) {
    for(int i = 0; i < 7; i++){
        event_t *events = week->days[i].events;
        event_t *temp = events;
        while(events != NULL){
            temp = events;
            free(temp->name);
            events = events->next;
            free(temp);
        }
        week->days[i].events = NULL;
        week->days[i].num_events = 0;
    }
    free(week);
}
