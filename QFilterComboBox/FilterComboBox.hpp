/**
 * @file FilterComboBox.hpp
 * @brief 声明一个支持输入即过滤的 Qt 下拉框控件。
 *        Declares a Qt combo-box widget that filters its items as the user types.
 *
 * 控件使用 QStringListModel 保存完整项目，并由 QCompleter 根据编辑框输入显示
 * 匹配候选。调用者通常只需要使用 QFilterComboBox。
 *
 * The widget stores all items in QStringListModel and uses QCompleter to show
 * candidates matching the editor text. Applications normally only need to use
 * QFilterComboBox.
 */

#pragma once

#include <QComboBox>
#include <QStringListModel>

/**
 * @brief 可编辑、可按输入内容实时过滤的字符串下拉框。
 *        An editable string combo box that filters items while the user types.
 *
 * 控件内部使用 QStringListModel 保存完整项目集合，并使用 QCompleter 显示匹配项。
 * 匹配规则为“不区分大小写的任意位置子串匹配”。例如输入 "alp" 可以匹配
 * "Alpha" 和 "Alpine"。
 *
 * Internally, QStringListModel stores the complete item collection and QCompleter
 * displays matching candidates. Matching is a case-insensitive substring search,
 * so, for example, "alp" matches both "Alpha" and "Alpine".
 *
 * @note 本类提供面向纯字符串列表的 setItems/addItem/addItems/clear 接口。
 *       若需要图标、自定义角色或多列数据，可扩展源模型接口。
 *       This class offers setItems/addItem/addItems/clear for plain strings.
 *       Extend the source-model API when icons, custom roles, or columns are needed.
 */
class QFilterComboBox : public QComboBox
{
    Q_OBJECT

public:
    /**
     * @brief 构造空的过滤下拉框并建立模型与补全器。
     *        Constructs an empty filtering combo box and wires its model and completer.
     * @param parent 父窗口部件；销毁父对象时会自动销毁本控件。
     *               Parent widget; deleting it also deletes this widget.
     */
    explicit QFilterComboBox(QWidget *parent = nullptr);

    /**
     * @brief 用新字符串列表替换全部项目。
     *        Replaces all items with a new string list.
     *
     * 此操作同时清空过滤文本和当前选择，使编辑框回到空白状态。
     * This also clears the filter and selection, leaving the editor empty.
     *
     * @param items 按显示顺序排列的新项目。New items in display order.
     */
    void setItems(const QStringList &items);

    /**
     * @brief 在完整源列表末尾追加一个项目。Appends one item to the full source list.
     * @param item 要追加的显示文本。Display text to append.
     * @note 若存在活动搜索文本，新项目只有在匹配时才出现在候选窗口中。
     *       With an active query, the new item appears in the completion popup only if it matches.
     */
    void addItem(const QString &item);

    /**
     * @brief 按给定顺序批量追加项目。Appends multiple items in the supplied order.
     * @param items 要追加的项目；空列表不会改变控件状态。
     *              Items to append; an empty list leaves the widget unchanged.
     *
     * 追加期间会保留编辑框中的搜索文本以及“尚未选择项目”的状态。
     * The editor search text and the “no item selected” state are preserved.
     */
    void addItems(const QStringList &items);

    /**
     * @brief 删除所有项目，并清空过滤文本和当前选择。
     *        Removes every item and clears both the filter and current selection.
     */
    void clear();

private:
    /** 保存全部字符串，并同时作为 QComboBox 与 QCompleter 的数据源。
     *  Stores all strings and serves as the model for both QComboBox and QCompleter. */
    QStringListModel *m_sourceModel = nullptr;
};
