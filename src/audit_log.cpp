#include "audit_log.h"

#include <string>
#include <cstdint>

AuditLog::AuditLog( const std::string &entityType,
                    const std::int64_t &entityId,
                    const std::string &operation,
                    const std::int64_t &userId,
                    const std::string &date )
    : entityType{entityType},
      entityId{entityId},
      operation{operation},
      userId{userId},
      date{date}
{
}

std::string AuditLog::getEntityType()
{
    return entityType;
}

std::int64_t AuditLog::getEntityId()
{
    return entityId;
}

std::string AuditLog::getOperation()
{
    return operation;
}

std::int64_t AuditLog::getUserId()
{
    return userId;
}

std::string AuditLog::getDate()
{
    return date;
}
