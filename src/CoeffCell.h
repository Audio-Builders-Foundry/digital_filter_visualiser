class CoefficientCell final
    : public juce::Label
{
public:

    CoefficientCell (int row, const juce::String& colName)
        : row (row)
        , columnName (colName) 
    {
        setEditable(true, true, false);
        setWantsKeyboardFocus (true);
        setHelpText ("Edit, then press Enter to confirm or Escape to cancel");
    }

    int getRow() {return row;}

    juce::String& getColumnName() {return columnName;}

    std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override
    {
        struct CellHandler final : juce::AccessibilityHandler
        {
            explicit CellHandler(CoefficientCell& c)
                : juce::AccessibilityHandler(c, juce::AccessibilityRole::editableText)
            {}

            juce::String getTitle() const override
            {
                const CoefficientCell& cell = static_cast<const CoefficientCell&>(getComponent());
                return ("Row " + juce::String(cell.row + 1) + ", " + cell.columnName + ", " + cell.getText());
            }
        };
        return std::make_unique<CellHandler>(*this);
    }

private:

    juce::String columnName;
    int row;

    void editorShown (juce::TextEditor* textEditor) override
    {
        // restrict input when editor appears
        textEditor->setInputRestrictions(0, "0123456789.-");

        const juce::String announcement { "Have entered edit text. After editing coefficient value, press Enter to save change, or Escape to cancel change." };
        juce::AccessibilityHandler::postAnnouncement (announcement, juce::AccessibilityHandler::AnnouncementPriority::high);
        juce::Label::editorShown (textEditor);
    }

    void editorAboutToBeHidden (juce::TextEditor* textEditor) override
    {
        const juce::String announcement { "Left edit mode, changes canceled." }; // TODO : REQUIRES TEST --> "Changes canceled" may be announced even if changes have beenn applied.
        juce::AccessibilityHandler::postAnnouncement (announcement, juce::AccessibilityHandler::AnnouncementPriority::high);
        juce::Label::editorAboutToBeHidden (textEditor);
    }

    void textEditorTextChanged (juce::TextEditor& textEditor) override
    {
        const juce::String announcement { textEditor.getText() };
        juce::AccessibilityHandler::postAnnouncement (announcement, juce::AccessibilityHandler::AnnouncementPriority::high);
        juce::Label::textEditorTextChanged (textEditor);
    }

    void textWasEdited() override
    {
        const juce::String announcement { "Coefficient set to " + getText() };
        juce::AccessibilityHandler::postAnnouncement (announcement, juce::AccessibilityHandler::AnnouncementPriority::high);
    }
};