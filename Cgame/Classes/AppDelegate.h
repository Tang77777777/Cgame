#pragma once

#include "cocos2d.h"

/**
 * 应用入口与生命周期管理。
 *
 * 职责：
 * - 初始化引擎与窗口。
 * - 设置渲染参数并启动首个场景。
 */
class AppDelegate : private cocos2d::Application
{
public:
    /**
     * 构造函数。
     */
    AppDelegate();

    /**
     * 析构函数。
     */
    ~AppDelegate() override;

    /**
     * 设置图形上下文属性。
     */
    void initGLContextAttrs() override;

    /**
     * 应用启动回调：初始化首个场景与窗口。
     *
     * 返回：
     * - 是否启动成功
     */
    bool applicationDidFinishLaunching() override;

    /**
     * 进入后台回调：暂停动画、释放音频等。
     */
    void applicationDidEnterBackground() override;

    /**
     * 回到前台回调：恢复动画、恢复音频等。
     */
    void applicationWillEnterForeground() override;
};
