#ifndef SRC_AUDIT_LOG_H
#define SRC_AUDIT_LOG_H

#include <string>
#include <cstdint>

class AuditLog
{
    private:
        std::string entityType;
        std::int64_t entityId;
        std::string operation;
        std::int64_t userId;
        std::string date;
    public:
        AuditLog( const std::string &entityType,
                  const std::int64_t &entityId,
                  const std::string &operation,
                  const std::int64_t &userId,
                  const std::string &date );
        std::string getEntityType();
        std::int64_t getEntityId();
        std::string getOperation();
        std::int64_t getUserId();
        std::string getDate();
};

#endif // SRC_AUDIT_LOG_H
