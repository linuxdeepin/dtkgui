// SPDX-FileCopyrightText: 2022 - 2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later

#include <gtest/gtest.h>
#include <DDciIcon>
#include <DGuiApplicationHelper>
#include <DPlatformTheme>
#include <QIcon>
#include <QPainter>
#include <QIODevice>
#include <private/qicon_p.h>
#include "dciiconengine_p.h"
#include "diconproxyengine_p.h"

DGUI_USE_NAMESPACE

class GTEST_API_ ut_DDciIconEngine : public testing::Test
{
protected:
    void SetUp() override;
    void TearDown() override;

    DDciIconEngine *mIconEngine = nullptr;
};

void ut_DDciIconEngine::SetUp()
{
    mIconEngine = new DDciIconEngine("test_selected_indicator");
}

void ut_DDciIconEngine::TearDown()
{
    delete mIconEngine;
}

TEST_F(ut_DDciIconEngine, actualSize)
{
    QSize size(32, 32);

    QSize iconSize = mIconEngine->actualSize(size, QIcon::Normal, QIcon::On);
    ASSERT_FALSE(iconSize.isEmpty());
    ASSERT_EQ(iconSize, QSize(16, 16)); // 该图标只有16这个大小。。
}

TEST_F(ut_DDciIconEngine, pixmap)
{
    QPixmap iconenginePixmap = mIconEngine->pixmap(QSize(32, 32), QIcon::Normal, QIcon::On);

    ASSERT_FALSE(iconenginePixmap.isNull());
}

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
TEST_F(ut_DDciIconEngine, pixmapDevicePixelRatio)
{
    auto *engine = new DIconProxyEngine(QStringLiteral("test_selected_indicator"),
                                        DIconTheme::DontFallbackToQIconFromTheme);
    const QIcon icon(engine);
    ASSERT_EQ(engine->proxyKey(), QStringLiteral("DDciIconEngine"));

    const QSize logicalSize(38, 38);
    for (const qreal dpr : {1.0, 1.25, 1.5, 2.0, 1.0}) {
        SCOPED_TRACE(dpr);
        const QPixmap pixmap = icon.pixmap(logicalSize, dpr, QIcon::Normal, QIcon::On);
        ASSERT_FALSE(pixmap.isNull());
        EXPECT_EQ(pixmap.size(), logicalSize * dpr);
        EXPECT_DOUBLE_EQ(pixmap.devicePixelRatio(), dpr);
    }

    const qreal applicationDpr = qApp->devicePixelRatio();
    ASSERT_GT(applicationDpr, 1.0);
    const QPixmap pixmap = icon.pixmap(logicalSize);
    EXPECT_EQ(pixmap.size(), logicalSize * applicationDpr);
    EXPECT_DOUBLE_EQ(pixmap.devicePixelRatio(), applicationDpr);
}
#else
TEST_F(ut_DDciIconEngine, scaledPixmapUsesDeviceSize)
{
    QIconEngine::ScaledPixmapArgument arg {QSize(76, 76), QIcon::Normal, QIcon::Off, 2.0, QPixmap()};
    mIconEngine->virtual_hook(QIconEngine::ScaledPixmapHook, &arg);
    ASSERT_FALSE(arg.pixmap.isNull());
    EXPECT_EQ(arg.pixmap.size(), QSize(76, 76));
}
#endif

TEST_F(ut_DDciIconEngine, paint)
{
    QImage iconImage(QSize(32, 32), QImage::Format_ARGB32);
    QPainter iconPainter(&iconImage);

    mIconEngine->paint(&iconPainter, QRect({0, 0}, iconImage.size()), QIcon::Normal, QIcon::On);
    ASSERT_FALSE(iconImage.isNull());
}

TEST_F(ut_DDciIconEngine, key)
{
    QIcon icon(new DDciIconEngine("test_selected_indicator"));
    ASSERT_EQ(icon.data_ptr()->engine->key(), "DDciIconEngine");
}

TEST_F(ut_DDciIconEngine, clone)
{
    auto clone = mIconEngine->clone();
    ASSERT_FALSE(!clone);
    delete clone;
}

TEST_F(ut_DDciIconEngine, read)
{
    QByteArray data;
    QString iconName = "test_selected_indicator";
    QString iconThemeName = DGuiApplicationHelper::instance()->applicationTheme()->iconThemeName();
    QDataStream out(&data, QIODevice::WriteOnly);
    out << iconThemeName << iconName;

    QDataStream in(&data, QIODevice::ReadOnly);
    mIconEngine->read(in);

    ASSERT_EQ(mIconEngine->iconName(), iconName);
}

TEST_F(ut_DDciIconEngine, write)
{
    QByteArray data;
    QDataStream out(&data, QIODevice::WriteOnly);
    mIconEngine->write(out);
    QString iconName, iconThemeName;

    QDataStream in(&data, QIODevice::ReadOnly);
    in >> iconThemeName >> iconName ;

    ASSERT_EQ(mIconEngine->iconName(), iconName);
}

TEST_F(ut_DDciIconEngine, iconName)
{
    ASSERT_EQ(mIconEngine->iconName(), "test_selected_indicator");
}
