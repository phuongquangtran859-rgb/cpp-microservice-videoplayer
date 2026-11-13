#include "svc_data.h"

namespace svc_file
{
    SvcData::SvcData(const biteodb::mysql_settings& ms, 
            const biteredis::redis_settings& rs, 
            const bitemq::MQClient::ptr& mq)
    {
        _mysql = biteodb::DBFactory::mysql(ms);
        _redis = biteredis::RedisFactory::create(rs);
        _cache_sync = vp_data::RemoveCacheFactory::create(mq, _redis);
    }
    
    std::optional<std::string> SvcData::getSessionUser(const std::string& session_id)
    {   
        try 
        {
            odb::transaction mtx(_mysql->begin());
            auto& m = mtx.database();
            auto rtx = _redis->transaction(false, false);
            auto r = rtx.redis();
            vp_data::SessionData tbl_session(m, r, _cache_sync);
            auto ss = tbl_session.selectBySid(session_id);
            mtx.commit();
            if (ss)
            {
                return *ss->user_id();
            }
        } 
        catch (const std::exception& e) 
        {
            ERR("获取session: {} 信息异常: {}", session_id, e.what());
        }
        return std::optional<std::string>();
    }

    bool SvcData::newFileMeta(vp_data::File& file)
    {
        try 
        {
            odb::transaction mtx(_mysql->begin());
            vp_data::FileData tbl_file(mtx);
            tbl_file.insert(file);
            mtx.commit();
        } 
        catch (const std::exception& e) 
        {
            ERR("新增文件信息异常: {}", e.what());
            return false;
        }
        return true;
    }

    bool SvcData::removeFileMeta(const std::string& file_id)
    {
        try 
        {
            odb::transaction mtx(_mysql->begin());
            vp_data::FileData tbl_file(mtx);
            tbl_file.remove(file_id);
            mtx.commit();
        } 
        catch (const std::exception& e) 
        {
            ERR("删除文件信息异常: {}", e.what());
            return false;
        }
        return true;
    }

    vp_data::File::ptr SvcData::getFileMeta(const std::string& file_id)
    {
        try 
        {
            odb::transaction mtx(_mysql->begin());
            vp_data::FileData tbl_file(mtx);
            auto file = tbl_file.selectById(file_id);
            mtx.commit();
            return file;
        } 
        catch (const std::exception& e) 
        {
            ERR("查询文件信息异常: {}", e.what());
        }
        return nullptr;
    }
}
