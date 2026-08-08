#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATA 512
#define MAX_ROWS 100

struct Address {
  int id;
  int set;
  char *name;
  char *email;
};

struct Database {
  int max_data;
  int max_rows;
  struct Address *rows;
};

struct Connection {
  FILE *file;
  struct Database *db;
};
struct Connection *conn;

void Database_close();

void die(const char *message) {
  if (errno) {
    perror(message);
  } else {
    printf("ERROR: %s\n", message);
  }
  Database_close();
  exit(1);
}

void Address_print(struct Address *addr) {
  printf("%d %s %s\n", addr->id, addr->name, addr->email);
}

void Database_load() {
  struct Database *db = conn->db;

  int rc = fread(&db->max_data, sizeof(int), 1, conn->file);
  if (rc != 1)
    die("Failed to load max_data.");

  rc = fread(&db->max_rows, sizeof(int), 1, conn->file);
  if (rc != 1)
    die("Failed to load max_rows.");

  db->rows = malloc(sizeof(struct Address) * db->max_rows);
  if (!db->rows)
    die("Memory error for rows.");

  for (int i = 0; i < db->max_rows; i++) {
    struct Address *addr = &db->rows[i];
    addr->name = malloc(db->max_data);
    addr->email = malloc(db->max_data);
    if (!addr->name || !addr->email)
      die("Memory error for address fields.");

    rc = fread(&addr->id, sizeof(int), 1, conn->file);
    if (rc != 1)
      die("Failed to load address id.");

    rc = fread(&addr->set, sizeof(int), 1, conn->file);
    if (rc != 1)
      die("Failed to load address set.");

    rc = fread(addr->name, db->max_data, 1, conn->file);
    if (rc != 1)
      die("Failed to load address name.");

    rc = fread(addr->email, db->max_data, 1, conn->file);
    if (rc != 1)
      die("Failed to load address email.");
  }
}

void Database_open(const char *filename, char mode, int max_data,
                   int max_rows) {
  conn = malloc(sizeof(struct Connection));
  if (!conn)
    die("Memory error");

  conn->db = malloc(sizeof(struct Database));
  if (!conn->db)
    die("Memory error");

  if (mode == 'c') {
    conn->file = fopen(filename, "w");
    if (!conn->file)
      die("Failed to open the file");

    conn->db->max_data = max_data;
    conn->db->max_rows = max_rows;
    conn->db->rows = malloc(sizeof(struct Address) * max_rows);
    if (!conn->db->rows)
      die("Memory error for rows.");

    for (int i = 0; i < max_rows; i++) {
      conn->db->rows[i].name = malloc(max_data);
      conn->db->rows[i].email = malloc(max_data);
      if (!conn->db->rows[i].name || !conn->db->rows[i].email)
        die("Memory error for address fields.");
    }
  } else {
    conn->file = fopen(filename, "r+");

    if (conn->file) {
      Database_load();
    }
  }

  if (!conn->file)
    die("Failed to open the file");
}

void Database_close() {
  if (conn) {
    if (conn->file)
      fclose(conn->file);
    if (conn->db) {
      if (conn->db->rows) {
        for (int i = 0; i < conn->db->max_rows; i++) {
          free(conn->db->rows[i].name);
          free(conn->db->rows[i].email);
        }
        free(conn->db->rows);
      }
      free(conn->db);
    }
    free(conn);
  }
}

void Database_write() {
  rewind(conn->file);
  struct Database *db = conn->db;

  int rc = fwrite(&db->max_data, sizeof(int), 1, conn->file);
  if (rc != 1)
    die("Failed to write max_data.");

  rc = fwrite(&db->max_rows, sizeof(int), 1, conn->file);
  if (rc != 1)
    die("Failed to write max_rows.");

  for (int i = 0; i < db->max_rows; i++) {
    struct Address *addr = &db->rows[i];

    rc = fwrite(&addr->id, sizeof(int), 1, conn->file);
    if (rc != 1)
      die("Failed to write address id.");

    rc = fwrite(&addr->set, sizeof(int), 1, conn->file);
    if (rc != 1)
      die("Failed to write address set.");

    rc = fwrite(addr->name, db->max_data, 1, conn->file);
    if (rc != 1)
      die("Failed to write address name.");

    rc = fwrite(addr->email, db->max_data, 1, conn->file);
    if (rc != 1)
      die("Failed to write address email.");
  }

  rc = fflush(conn->file);
  if (rc == -1)
    die("Cannot flush database.");
}

void Database_create() {
  for (int i = 0; i < conn->db->max_rows; i++) {
    struct Address *addr = &conn->db->rows[i];
    addr->id = i;
    addr->set = 0;
    memset(addr->name, 0, conn->db->max_data);
    memset(addr->email, 0, conn->db->max_data);
  }
}

void Database_find(char *name) {
  for (int i = 0; i < conn->db->max_rows; i++) {
    struct Address *addr = &conn->db->rows[i];
    if (addr->set && strcmp(addr->name, name) == 0) {
      Address_print(addr);
      return;
    }
  }
  die("Name not found");
}

void Database_set(int id, const char *name, const char *email) {
  struct Address *addr = &conn->db->rows[id];
  if (addr->set)
    die("Already set, delete it first");

  addr->set = 1;
  char *res = strncpy(addr->name, name, conn->db->max_data - 1);
  if (!res)
    die("Name copy failed");
  addr->name[conn->db->max_data - 1] = '\0';

  res = strncpy(addr->email, email, conn->db->max_data - 1);
  if (!res)
    die("Email copy failed");
  addr->email[conn->db->max_data - 1] = '\0';
}

void Database_get(int id) {
  struct Address *addr = &conn->db->rows[id];

  if (addr->set) {
    Address_print(addr);
  } else {
    die("ID is not set");
  }
}

void Database_delete(int id) {
  struct Address *addr = &conn->db->rows[id];
  addr->set = 0;
  memset(addr->name, 0, conn->db->max_data);
  memset(addr->email, 0, conn->db->max_data);
}

void Database_list() {
  struct Database *db = conn->db;

  for (int i = 0; i < db->max_rows; i++) {
    struct Address *cur = &db->rows[i];

    if (cur->set) {
      Address_print(cur);
    }
  }
}

int main(int argc, char *argv[]) {
  if (argc < 3)
    die("USAGE: ex17 <dbfile> <action> [action params]");

  char *filename = argv[1];
  char action = argv[2][0];
  int max_data = 512;
  int max_rows = 100;

  if (action == 'c') {
    if (argc < 5)
      die("USAGE: ex17 <dbfile> c <max_data> <max_rows>");

    max_data = atoi(argv[3]);
    max_rows = atoi(argv[4]);

    if (max_data <= 0 || max_rows <= 0)
      die("max_data and max_rows must be positive");
  }

  Database_open(filename, action, max_data, max_rows);
  int id = 0;

  if (action != 'c' && argc > 3)
    id = atoi(argv[3]);

  if (action != 'c' && id >= conn->db->max_rows)
    die("There's not that many records.");

  switch (action) {
  case 'c':
    Database_create();
    Database_write();
    break;

  case 'f':
    if (argc != 4) {
      die("Need a name to find");
    }
    Database_find(argv[3]);
    Database_write();
    break;

  case 'g':
    if (argc != 4)
      die("Need an id to get");

    Database_get(id);
    break;

  case 's':
    if (argc != 6)
      die("Need id, name, email to set");

    Database_set(id, argv[4], argv[5]);
    Database_write();
    break;

  case 'd':
    if (argc != 4)
      die("Need id to delete");

    Database_delete(id);
    Database_write();
    break;

  case 'l':
    Database_list();
    break;
  default:
    die("Invalid action, only: c=create, g=get, s=set, d=del, l=list");
  }

  Database_close();

  return 0;
}