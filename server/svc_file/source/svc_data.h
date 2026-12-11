#pragma once
#include <file.h>
#include <session.h>
#include <remove_cache.h>

namespace svc_file
{
    class SvcData
    {
    public:
        using ptr = std::shared_ptr<SvcData>;
        SvcData(const biteodb::mysql_settings& ms, 
                const biteredis::redis_settings& rs, 
                const bitemq::MQClient::ptr& mq);
        std::optional<std::string> getSessionUser(const std::string& session_id);
        bool newFileMeta(vp_data::File& file);
        bool removeFileMeta(const std::string& file_id);
        vp_data::File::ptr getFileMeta(const std::string& file_id);

    private:
        std::shared_ptr<sw::redis::Redis> _redis;
        std::shared_ptr<odb::database> _mysql;
        vp_data::RemoveCache::ptr _cache_sync;
    };
}