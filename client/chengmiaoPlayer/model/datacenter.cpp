#include "datacenter.h"

namespace model
{
DataCenter* DataCenter::instance = nullptr;

const KindAndTag *DataCenter::getKindAndTagsClassPtr()
{
    if (kindsAndTags == nullptr)
    {
        // 实例化kindsAndTags
        kindsAndTags = new KindAndTag();
    }
    return kindsAndTags;
}

DataCenter::DataCenter(QObject *parent)
        : QObject{parent}
    {}

    model::DataCenter *model::DataCenter::getInstance()
    {
        if (instance == nullptr)
        {
            instance = new DataCenter();
        }
        return instance;
    }
}