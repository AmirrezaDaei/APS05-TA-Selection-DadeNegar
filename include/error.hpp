#ifndef ERROR_HPP
#define ERROR_HPP

#include "manual.hpp"

class AppException : public runtime_error {
    public:
        explicit AppException(const string& msg) : runtime_error(msg) {}
        virtual void print() const { cerr << what(); }
};

class TableDoesNotExistException : public AppException {
    public:
        explicit TableDoesNotExistException(const string& tableName) 
            : AppException(responses::errors::TABLE_DOES_NOT_EXISTS_ERR_MSG(tableName)) {}
};

class DuplicateTableNameException : public AppException {
    public:
        DuplicateTableNameException()
            : AppException(responses::errors::DUPLICATE_TABLE_NAME_ERR_MSG) {}
};

class DuplicateFieldNameException : public AppException {
    public:
        DuplicateFieldNameException()
            : AppException(responses::errors::DUPLICATE_FIELD_NAME_ERR_MSG) {}
};

class MissingRequiredFieldValueException : public AppException {
    public:
        MissingRequiredFieldValueException()
            : AppException(responses::errors::MISSING_REQ_FIELD_VAL_ERR_MSG) {}
};

class DuplicateRequiredFieldValueException : public AppException {
    public:
        DuplicateRequiredFieldValueException()
            : AppException(responses::errors::DUPLICATE_REQ_FIELD_VAL_ERR_MSG) {}
};

class RecordMismatchException : public AppException {
    public:
        RecordMismatchException()
            : AppException(responses::errors::RECORD_MISMATCH_ERR_MSG) {}
};


#endif