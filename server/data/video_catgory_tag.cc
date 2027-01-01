#include "video_catgory_tag.h"

namespace vp_data
{
    VideoCategoryTagData::VideoCategoryTagData(odb::transaction& mtx) 
        : _mysql(mtx.database()) {}
    void VideoCategoryTagData::insert(const std::string& vid, unsigned int cid, unsigned int tid)
    {
        try 
        {
            vp_data::VideoCategoryTag vct(vid, cid, tid);
            _mysql.persist(vct);
        } 
        catch (const odb::exception& e) 
        {
            ERR("向数据库新增视频分类标签关系失败: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    void VideoCategoryTagData::remove(const std::string& vid)
    {
        try 
        {
            typedef odb::query<VideoCategoryTag> Query;
            _mysql.erase_query<VideoCategoryTag>(Query::video_id == vid);
        } 
        catch (const odb::exception& e) 
        {
            ERR("向数据库新增视频分类标签关系失败: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    void VideoCategoryTagData::getCategoryTags(const std::string& vid, size_t& cid, std::vector<size_t>& tags)
    {
        try 
        {
            typedef odb::query<VideoCategoryTag> Query;
            typedef odb::result<VideoCategoryTag> Result;
            Result result(_mysql.query<VideoCategoryTag>(Query::video_id == vid));
            if (result.empty() == false)
            {
                cid = result.begin()->category_id();
            }
            else 
            {
                WRN("未找到视频的分类标签信息: {}", vid);
                // throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
                return;
            }
            for (auto& r : result)
            {
                if (cid != r.category_id())
                {
                    ERR("一个视频仅能有一个分类, 但数据库中存在多个分类: {}-{}-{}", vid, cid, r.category_id());
                    throw vp_error::VPException(vp_error::VpError::DATA_ERROR);
                }
                cid = r.category_id();
                tags.push_back(r.tag_id());
            }
        } 
        catch (const odb::exception& e) 
        {
            ERR("向数据库新增视频分类标签关系失败: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
}
