#pragma once

#include <nodes/QNodeDataModel>

using Qt::NodeDataType;
using Qt::QtNodeData;

/// The class can potentially incapsulate any user data which
/// need to be transferred within the Node Editor graph
class IntegerData : public QtNodeData
{
public:

  IntegerData()
    : _number(0.0)
  {}

  IntegerData(int const number)
    : _number(number)
  {}

  NodeDataType type() const override
  {
    return NodeDataType {"integer",
                         "Integer"};
  }

  int number() const
  { return _number; }

  QString numberAsText() const
  { return QString::number(_number); }

private:

  int _number;
};
