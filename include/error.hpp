#ifndef ERROR_HPP
#define ERROR_HPP

#include "manual.hpp"

class AppException : public runtime_error {
    public:
        explicit AppException(const string& msg) : runtime_error(msg) {}
};

class TableDoesNotExistException : public AppException {
    public:
        explicit TableDoesNotExistException(const string& tableName) 
            : AppException(Responses::Errors::TABLE_DOES_NOT_EXISTS_ERR_MSG(tableName)) {}
};

class DuplicateTableNameException : public AppException {
    public:
        DuplicateTableNameException()
            : AppException(Responses::Errors::DUPLICATE_TABLE_NAME_ERR_MSG) {}
};

class DuplicateFieldNameException : public AppException {
    public:
        DuplicateFieldNameException()
            : AppException(Responses::Errors::DUPLICATE_FIELD_NAME_ERR_MSG) {}
};

class MissingRequiredFieldValueException : public AppException {
    public:
        MissingRequiredFieldValueException()
            : AppException(Responses::Errors::MISSING_REQ_FIELD_VAL_ERR_MSG) {}
};

class DuplicateRequiredFieldValueException : public AppException {
    public:
        DuplicateRequiredFieldValueException()
            : AppException(Responses::Errors::DUPLICATE_REQ_FIELD_VAL_ERR_MSG) {}
};

class RecordMismatchException : public AppException {
    public:
        RecordMismatchException()
            : AppException(Responses::Errors::RECORD_MISMATCH_ERR_MSG) {}
};

class UnknownCommand : public AppException {
    public:
        UnknownCommand()
            : AppException(Responses::Errors::UNKNOWN_COMMAND_ERR_MSG) {}
};

class OneRequiredFieldNeededException : public AppException {
    public:
        OneRequiredFieldNeededException()
            : AppException(Responses::Errors::ONE_REQ_FIELD_NEEDED_ERR_MSG) {}
};



#endif