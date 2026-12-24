#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"

void loadAppConfig(AppConfig *cfg) {
    strcpy(cfg->data_file, "inventory.txt");
    cfg->delimiter = '|';
    cfg->max_items = 100;
    strcpy(cfg->currency_symbol, "Rp");
    cfg->show_header = 1;

    FILE *file = fopen(CONFIG_FILE, "r");
    if (file == NULL) {
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\r\n")] = 0;
        if (line[0] == '#' || line[0] == ';' || line[0] == '[' || strlen(line) == 0) {
            continue;
        }

        char *eq = strchr(line, '=');
        if (!eq) continue;

        *eq = '\0';
        char *key = line;
        char *val = eq + 1;

        if (strcmp(key, "data_file") == 0 && strlen(val) > 0) {
            strncpy(cfg->data_file, val, sizeof(cfg->data_file) - 1);
            cfg->data_file[sizeof(cfg->data_file) - 1] = '\0';
        } else if (strcmp(key, "delimiter") == 0 && strlen(val) > 0) {
            cfg->delimiter = val[0];
        } else if (strcmp(key, "max_items") == 0) {
            int parsed = atoi(val);
            if (parsed > 0 && parsed <= MAX_CAPACITY) {
                cfg->max_items = parsed;
            }
        } else if (strcmp(key, "currency_symbol") == 0 && strlen(val) > 0) {
            strncpy(cfg->currency_symbol, val, sizeof(cfg->currency_symbol) - 1);
            cfg->currency_symbol[sizeof(cfg->currency_symbol) - 1] = '\0';
        } else if (strcmp(key, "show_header") == 0) {
            cfg->show_header = atoi(val) != 0 ? 1 : 0;
        }
    }

    fclose(file);
}
