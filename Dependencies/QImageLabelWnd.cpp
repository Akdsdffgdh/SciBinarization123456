#include <QWidget>
#include <QtWidgets/QApplication>
#include <QtGui/QtGui>

#include "QImageLabelWnd.h"
#include <iostream>


QImageLabelWnd::QImageLabelWnd(QWidget *parent)
	: QLabel(parent)
{
	// Q: 加载速度过慢
	SCIMV::SciCreateImageWnd((long)this->winId(), this->x(), this->y(), this->width(), this->height(), &imgWndID);
	//隐藏图像控件中部分不需要的工具
	SciSetToolbarVisible(imgWndID, SCI_BTN_LOADIMG | SCI_BTN_DRAWANNULAR | SCI_BTN_DRAWELLIPSE |
		SCI_BTN_DRAWLINE | SCI_BTN_DRAWPOLYGON | SCI_BTN_DRAWANYLINE | SCI_BTN_DRAWPOINT | SCI_BTN_DRAWCIRCLE, false); 
}

QImageLabelWnd::~QImageLabelWnd()
{
	long lRet = SciDestoryImageWnd(imgWndID);
}

void QImageLabelWnd::resizeEvent(QResizeEvent *event)
{
	// TODO: resize时渲染有点慢，尝试做延迟渲染
	SciMoveWindow(imgWndID, 0, 0, this->width(), this->height());
	SciRefresh(imgWndID);
	QLabel::resizeEvent(event);
}

bool QImageLabelWnd::nativeEvent(const QByteArray &eventType, void *message, long *result)
{
	//Q_UNUSED(eventType);

	if (eventType == "windows_generic_MSG" || eventType == "windows_dispatcher_MSG")
	{
		MSG* msg = reinterpret_cast<MSG*>(message);

		// DEBUG
		//qDebug() << "Event message: " << msg->message;

		if (msg->message == WM_SIZE_CHANGED_SHAPE)  // Event Message: 1124, ROI Edit
		{
			qDebug() << "msg->lParam: " << msg->lParam;
			qDebug() << "msg->wParam: " << msg->lParam;

			long long lP = msg->lParam;
			long long wP = msg->wParam;
			*result = 0;
			emit custom_shape_changed(wP, lP);

			return true;
		}
		if (msg->message == WM_MOUSEPRESS_POSITION)
		{
			emit mouseBottonDown();
			return true;
		}

		// Event Message: 528, which means 'Open Button' clicked,
		if (msg->message == 528)
		{
			emit wndClicked();
			return true;
		}

	}

	return QWidget::nativeEvent(eventType, message, result);
}

void QImageLabelWnd::GetImg(long long wndHandle, SciImage* image)
{
	SciGetCurrentImage(imgWndID,image);
}