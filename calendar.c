/**
 * CSE 29: Systems Programming and Software Tools
 * Spring Quarter 2025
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
    week_t *ptr = *week;
    event_t *new_event = malloc(sizeof(event_t));
    new_event->start_time = start_time;
    new_event->end_time = end_time;
    id_values++;
    new_event->id = id_values;
    new_event->name = name;
    
    while(ptr != NULL){
        if(start_time > ptr->date && start_time < ptr->date+86400){
            event_t *day_events = *(ptr->events);
            event_t *prev_event = NULL;
            while(day_events->next != NULL){
                if(day_events->start_time < start_time && day_events->next->start-time > start_time){
                    if(end_time > day_events->next->start_time){
                        return -1;
                    }
                    new_event->next = *(day_event->next);
                    day_event->next = *new_event;
                    return new_event->id;
                }
                day_events = day_events->next
            }
            day_events->next = new_event;
            return new_event->id;
        }
    }
    free(new_event);
    new_event = NULL;
    return -1;
}

int remove_event(week_t *week, int id) {
    week_t *ptr = *week;
    while(ptr != NULL){
        event_t *day_events = *(ptr->events);
        event_t *prev_event = NULL
        while(day_events != NULL){
            if(id == day_events->id){
                if(prev_event == NULL){
                    event_t *temp = day_events;
                    day_events = *(day_events->next);
                    free(temp);
                    temp = NULL;
                    return 0;
                }
                prev_event->next = day_events->next;
                free(day_events);
                day_events = NULL;
                return 0;
            }
            prev_event = day_events;
            day_events = day_events->next;
        }
        ptr = ptr->next;
    }
    return -1;
}

int search_event(week_t *week, const char *query, event_t *results[]) {
    week_t *ptr = *week;
    int index = 0;
    while(ptr != NULL){
        event_t event_ptr = *(ptr->events);
        while(event_ptr != NULL){
            if(strstr(event_ptr->name, query) != NULL){
                results[index] = event_ptr;
            }
            event_ptr = event_ptr->next;
        }
        ptr = ptr->next;
    }
    return index+1;
}

event_t *find_event(week_t *week, int id){
    week_t *ptr = *week;
    int index = 0;
    while(ptr != NULL){
        event_t event_ptr = ptr->events;
        while(event_ptr != NULL){
            if(event_ptr->id == id){
                return event_ptr;
            }
            event_ptr = event_ptr->next;
        }
        ptr = ptr->next;
    }
    return NULL;   
}

int reschedule_event(week_t *week, int id, time_t start_time, time_t end_time) {
    event_t *copy = find_event(week, id);
    char *copy_name = copy->name;

    int remove_success = remove_event(week, id);
    id_values--;
    int add_success = add_event(week, start_time, end_time, copy_name);

    if(add_success != -1 && remove_success != -1){
        return 0;
    }
    free(event_copy);
    event_copy = NULL;
    return -1;
}

int duplicate_event(week_t *week, int id, int day) {
    
}

void free_week(week_t *week) {
    // TODO
}
