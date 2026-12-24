#ifndef M5_ADMIN_H
#define M5_ADMIN_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct
{
    size_t selected;
    bool showing_details;
} Admin;

/* Returns false when Return is pressed on the team list. */
bool admin_update(Admin *admin, uint8_t pressed);
void admin_render(const Admin *admin);

#endif
