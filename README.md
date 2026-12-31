# DadeNegar — TA Selection Project

`DadeNegar` (داده‌نگار) is a lightweight, in-memory tabular data store implemented in C++20 for the **Advanced Programming (APS05) TA selection exam**. It provides an interactive, SQL-like command-line interface for creating tables, inserting records, updating data, and searching records with simple conditions.

> This project was developed as part of the TA selection process for the Advanced Programming course. The assignment description is also known as `APS05-TA`.

## Project Purpose

The goal of this project is to design and implement a simple data-management system that allows users to:

- Store structured data in named tables with fixed schemas.
- Define column names, types (`int` or `string`), and whether each column is required or optional.
- Insert, update, and query records using a compact, SQL-inspired command syntax.
- Keep all data in memory for the duration of the program.

The project is an educational exercise focused on object-oriented design, inheritance, polymorphism, parsing, and error handling in C++.

## Features

- **Two table types**
  - **Normal table**: columns may be required or optional; no uniqueness constraint on values.
  - **Enhanced table**: must have exactly one required column, and its values must be unique across all records.
- **Schema validation**
  - Unique table names across all table types.
  - Unique column names within a table.
  - Required-column presence checks on insertion.
  - Exactly one required column for enhanced tables.
- **CRUD operations**
  - Create normal/enhanced tables.
  - Drop tables.
  - Insert records.
  - Update matching records with `where ... set ...`.
  - Select requested columns from matching records.
- **Query operators**
  - `=` equal
  - `!=` not equal
  - `<` less than
  - Operators work on both `int` and `string` columns (`int` comparisons are numeric; `string` comparisons are lexicographical).
- **Ordered output**
  - Normal tables preserve insertion order.
  - Enhanced tables sort records by the queried/required column before displaying results.
- **Error handling**
  - Descriptive error messages for missing tables, duplicate names, missing required values, duplicate required values, unknown commands, and empty query results.

## Project Structure

```text
.
├── Makefile                 # Build system
├── README.md
├── include/
│   ├── DadeNegar.hpp        # Top-level database manager
│   ├── cli.hpp              # Interactive command-line parser/handler
│   ├── error.hpp            # Custom exception hierarchy
│   ├── manual.hpp           # Shared includes, constants, messages, keywords
│   └── table.hpp            # Table / EnhancedTable classes and FieldSchema
└── src/
    ├── DadeNegar.cpp        # Database operations
    ├── cli.cpp              # Command parsing and output formatting
    ├── main.cpp             # Program entry point
    ├── manual.cpp           # String splitting helper
    └── table.cpp            # Table implementation, matching, sorting
```

## Build & Run

Requirements: a C++20-compatible compiler (`g++` is used by the Makefile).

```bash
make        # Build the executable named DadeNegar
./DadeNegar # Run the interactive CLI
```

Other targets:

```bash
make run    # Build (if needed) and run
make clean  # Remove build artifacts and the executable
```

The program reads commands from standard input, one command per line, and writes results to standard output (errors go to standard error).

## Command Reference

> Tokens are separated by spaces. Avoid spaces inside table names, column names, or values. Columns are separated by `;`, and field/value pairs are separated by `:`.

### Table Definition Format

Each column definition is:

```text
<field_name> <field_type> <required|optional>
```

- `field_type` is `int` or `string`.
- `required` means the field must have a non-empty value on every insert.
- `optional` means the field may be omitted.

### Create a Normal Table

```text
create_table <table_name> <field1> <type1> <required|optional>;<field2> <type2> <required|optional> ...
```

Example:

```text
create_table users name string required;age int optional
```

Output:

```text
Success: Table users created successfully
```

Possible errors:

```text
Error: A table with this name already exists
Error: Duplicate field name in table definition
```

### Create an Enhanced Table

```text
create_enhanced_table <table_name> <field1> <type1> <required|optional>;<field2> <type2> <required|optional> ...
```

An enhanced table must define **exactly one required column**. That column acts as the unique key for records.

Example:

```text
create_enhanced_table students student_id int required;name string optional;last_name string optional
```

Output:

```text
Success: Table students created successfully
```

Possible errors:

```text
Error: A table with this name already exists
Error: Duplicate field name in table definition
Error: One required field needed in table definition
```

### Drop a Table

```text
drop_table <table_name>
```

Example:

```text
drop_table users
```

Output:

```text
Success: Table users deleted successfully
```

Possible error:

```text
Error: Table users does not exist
```

### Insert a Record

```text
insert into <table_name> <field1>:<value1>;<field2>:<value2> ...
```

Examples:

```text
insert into users name:kourosh;age:22
insert into students student_id:1;name:parisa;last_name:yahyapour
```

Output:

```text
Success: Record inserted into table successfully
```

Possible errors:

```text
Error: Table <table_name> does not exist
Error: Missing value for required field
Error: Duplicate value for required field
```

Notes:

- Every required field must be provided with a non-empty value.
- In an enhanced table, the required field value must be unique among existing records.
- Unspecified optional fields are simply absent from the stored record.

### Update Records

```text
update <table_name> where <field_name> <operator> <value> set <update_field> <new_value>
```

Example:

```text
update users where age < 30 set name parisa
```

Output:

```text
Success: Record updated in table
```

This updates `<update_field>` to `<new_value>` for every record matching the condition.

### Search Records

```text
select <field1>;<field2>;... from <table_name> where <search_field> <operator> <value>
```

Example:

```text
select name from users where age != 18
```

Output format (one line per match):

```text
1. <search_field_value> : <requested_field_1_value> : <requested_field_2_value> ...
```

Example output:

```text
1. 22 : kourosh
```

Possible errors:

```text
Error: Table <table_name> does not exist
Error: No matching records found
```

Notes:

- The output always begins with the value of the search field, followed by the requested fields.
- For normal tables, matching records are printed in insertion order.
- For enhanced tables, matching records are sorted in ascending order by the search/required field before printing.
- If a requested column does not exist on a record, it is skipped.

## Example Session

```text
create_table users name string required;age int optional
insert into users name:kourosh;age:22
insert into users name:parisa;age:18
select name from users where age != 18
update users where age < 30 set name ali
select name;age from users where age = 18
drop_table users
```

## Design Overview

- `DadeNegar`: owns a map of table names to `std::shared_ptr<Table>` and exposes create/drop/insert/update/search operations.
- `Table`: stores schema (`FieldSchema`) and records (`map<string, string>`), implements insert, update, search, and matching logic.
- `EnhancedTable`: inherits from `Table`, enforces a single required unique column, validates duplicate required values on insertion, and overrides `sortBy` to sort by the queried required field.
- `CliHandler`: parses command lines with `std::istringstream`, dispatches commands to `DadeNegar`, and prints results/errors.
- Custom exceptions in `error.hpp` derive from `AppException` and carry user-facing messages from `manual.hpp`.
- Operator names and command keywords are centralized in the `PromptKeywords`, `Operators`, `Responses`, and `Parse` namespaces.

## Assumptions & Limitations

- The program runs fully in memory; data is lost when the process exits.
- There is no persistence, indexing, transactions, or concurrency control.
- Table schemas are fixed after creation; there is no `alter table`.
- Input parsing assumes well-formed commands and no spaces inside names or values.
- The current implementation supports a single condition per `update`/`select` command.
- The assignment specification describes the project as part of the TA selection process; this README documents the implementation as provided in this repository.
