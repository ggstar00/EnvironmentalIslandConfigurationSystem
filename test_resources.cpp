#include <QApplication>
#include <QResource>
#include <QDir>
#include <QDebug>
#include <iostream>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    std::cout << "=== Qt资源检查程序 ===" << std::endl;

    // 列出所有注册的资源
    std::cout << "\n1. 检查注册的资源前缀：" << std::endl;
    QDir resourceDir(":");
    QStringList prefixes = resourceDir.entryList();
    for (const QString &prefix : prefixes)
    {
        std::cout << "  前缀: " << prefix.toStdString() << std::endl;
    }

    // 检查根目录下的内容
    std::cout << "\n2. 检查根资源目录 ':/' 的内容：" << std::endl;
    QDir rootDir(":/");
    QStringList rootEntries = rootDir.entryList();
    for (const QString &entry : rootEntries)
    {
        std::cout << "  " << entry.toStdString() << std::endl;
    }

    // 检查icons目录
    std::cout << "\n3. 检查 ':/icons/' 目录的内容：" << std::endl;
    QDir iconsDir(":/icons");
    if (iconsDir.exists())
    {
        QStringList iconFiles = iconsDir.entryList();
        std::cout << "  找到 " << iconFiles.size() << " 个文件：" << std::endl;
        for (const QString &file : iconFiles)
        {
            std::cout << "    " << file.toStdString() << std::endl;
        }
    }
    else
    {
        std::cout << "  ❌ ':/icons/' 目录不存在" << std::endl;
    }

    // 测试特定文件
    std::cout << "\n4. 测试特定SVG文件：" << std::endl;
    QStringList testFiles = {
        ":/icons/rectangle.svg",
        ":/icons/circle.svg",
        ":/icons/button.svg",
        ":/icons/fgd_tower.svg"};

    for (const QString &file : testFiles)
    {
        QResource resource(file);
        std::cout << "  " << file.toStdString() << ": ";
        if (resource.isValid())
        {
            std::cout << "✅ 存在 (大小: " << resource.size() << " 字节)" << std::endl;
        }
        else
        {
            std::cout << "❌ 不存在或无效" << std::endl;
        }
    }

    return 0;
}
