#ifndef CONFIG_H
#define CONFIG_H

#define CONFIG_FILE "config.ini"
#define MAX_CAPACITY 1000

typedef struct {
    char data_file[128];
    char delimiter;
    int max_items;
    char currency_symbol[16];
    int show_header;
} AppConfig;

void loadAppConfig(AppConfig *cfg);

#endif // CONFIG_H
