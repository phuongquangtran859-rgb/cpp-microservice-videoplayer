#pragma once
#include <bite_scaffold/odb.h>
#include <bite_scaffold/redis.h>
#include <bite_scaffold/mq.h>
#include <bite_scaffold/log.h>
#include <bite_scaffold/util.h>
#include "../common/error.h"

#include "data.h"
#include <data-odb.hxx>
#include <odb/database.hxx>
#include <odb/transaction.hxx>

namespace vp_data
{
    class VideoCategoryTagData
    {
    public:
        using ptr = std::shared_ptr<VideoCategoryTagData>;
        VideoCategoryTagData(odb::transaction& mtx);
        void insert(const std::string& vid, unsigned int cid, unsigned int tid);
        void remove(const std::string& vid);
        void getCategoryTags(const std::string& vid, size_t& cid, std::vector<size_t>& tags);

    private:
        odb::database& _mysql;
    };
}