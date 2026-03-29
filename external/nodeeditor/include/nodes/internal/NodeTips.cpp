#pragma once

#include "NodeTips.hpp"
#include "QDialog"
#include "QtNode.hpp"

NodeTips::NodeTips(const QString& msg, Qt::NodeGeometry* parent)
{
//	Qt::NodeGeometry.SetupTips(this);

	setWindowFlags(Qt::FramelessWindowHint | Qt::Tool | Qt::WindowStaysOnTopHint);
	setAttribute(Qt::WA_TranslucentBackground);

	initText("一个提示框");

	_QTimer = new QTimer(this);
	_QTimer->setSingleShot(true);
	connect(_QTimer, &QTimer::timeout, this, [=]() {this->close(); });

}

NodeTips::NodeTips::~NodeTips()
{
	if (this->_QTimer != Q_NULLPTR)
	{
		this->_QTimer->deleteLater();
	}
}

void NodeTips::startTimer()
{
	this->_QTimer->start(3);
}

void NodeTips::initText(const QString& msg)
{
	_label.setText(msg);
}