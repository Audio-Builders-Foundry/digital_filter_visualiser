#include "ComplexPlaneComponent.h"

ComplexPlaneComponent::
ComplexPlaneComponent(AudioPluginAudioProcessor* p)
    : processorRef(*p)
    , editor(p)
    , lockLabel("Lock", "LOCK:")
    , defaultInteractionButton("NONE")
    , constantMagnitudeInteractionButton("MAGN.")
    , constantAngleInteractionButton("ANGLE")
    , addRootButton("ADD ZERO (1;0)")
{
    setName("PLOT");
    
    // TODO(ry): some generatable looking code here

    defaultInteractionButton.setTooltip("Roots can be moved in any direction");
    constantMagnitudeInteractionButton.setTooltip("Roots can be moved preserving their magnitudes");
    constantAngleInteractionButton.setTooltip("Roots can be moved preserving their angles");
    addRootButton.setTooltip("Add root");

    defaultInteractionButton.addMouseListener(this, false);
    constantMagnitudeInteractionButton.addMouseListener(this, false);
    constantAngleInteractionButton.addMouseListener(this, false);

    defaultInteractionButton.setClickingTogglesState(true);
    constantMagnitudeInteractionButton.setClickingTogglesState(true);
    constantAngleInteractionButton.setClickingTogglesState(true);

    defaultInteractionButton.setRadioGroupId(InteractionToggleGroupID);
    constantMagnitudeInteractionButton.setRadioGroupId(InteractionToggleGroupID);
    constantAngleInteractionButton.setRadioGroupId(InteractionToggleGroupID);

    defaultInteractionButton.onClick = [this]() {
        if (defaultInteractionButton.getToggleState())
        {
            editor.setInteractionMode(0, true);
        }
        };
    constantMagnitudeInteractionButton.onClick = [this]() {
        if (constantMagnitudeInteractionButton.getToggleState())
        {
            editor.setInteractionMode(editor.InteractionFlag_constantMagnitude, true);
        }
        };
    constantAngleInteractionButton.onClick = [this]() {
        if (constantAngleInteractionButton.getToggleState())
        {
            editor.setInteractionMode(editor.InteractionFlag_constantAngle, true);
        }
        };

    addRootButton.onClick = [this] {
        processorRef.filterState->um->beginNewTransaction();
        processorRef.filterState->add(1);
        };

    addAndMakeVisible(lockLabel);
    addAndMakeVisible(defaultInteractionButton);
    addAndMakeVisible(constantMagnitudeInteractionButton);
    addAndMakeVisible(constantAngleInteractionButton);
    addAndMakeVisible(addRootButton);

    editor.onInteractionModeChanged = [this](const bool constantMagnitude, const bool constantAngle)
        {
            constantMagnitudeInteractionButton
                .setToggleState(constantMagnitude, juce::dontSendNotification);
            constantAngleInteractionButton
                .setToggleState(constantAngle, juce::dontSendNotification);
            defaultInteractionButton
                .setToggleState(!constantMagnitude && !constantAngle,
           		juce::dontSendNotification);
        };

    defaultInteractionButton.setToggleState(true, juce::sendNotification);

    addAndMakeVisible(editor);
}

void ComplexPlaneComponent::
resized(void)
{
    PROFILE_FUNCTION();

    DFVComponent::resized();

    int y = reducedBounds.getY();
    lockLabel.setBounds(reducedBounds.getX(), y, buttonsWidth, buttonsHeight);
    defaultInteractionButton.setBounds(lockLabel.getRight(), y, buttonsWidth, buttonsHeight);
    constantMagnitudeInteractionButton.setBounds(defaultInteractionButton.getRight() + padding, y, buttonsWidth, buttonsHeight);
    constantAngleInteractionButton.setBounds(constantMagnitudeInteractionButton.getRight() + padding, y, buttonsWidth, buttonsHeight);
    addRootButton.setBounds(reducedBounds.getWidth() - addButtonWidth, y, addButtonWidth, buttonsHeight);

    reducedBounds.removeFromTop(constantMagnitudeInteractionButton.getHeight() + padding);
    int reduce = padding + (int)std::sqrt(innerCornerSize) + 1;
    auto editorRect = reducedBounds.reduced(reduce, reduce);
    editor.setBounds(editorRect);

    //{
//    auto thirdWidth = area.getWidth() / 3;
//}
}

void ComplexPlaneComponent::
paint(juce::Graphics& g)
{
    PROFILE_FUNCTION();

    g.setColour(findColour(DFVLookAndFeel::blackBackgroundColourId));
    g.fillRoundedRectangle(reducedBounds.toFloat(), innerCornerSize);
    g.setColour(findColour(DFVLookAndFeel::controlOutlineColourId));
    g.drawRoundedRectangle(reducedBounds.toFloat(), innerCornerSize, 0.25f);

    auto innerRect = reducedBounds.reduced(padding, padding);
    g.setColour(findColour(DFVLookAndFeel::plotBackgroundColourId));
    g.fillRoundedRectangle(innerRect.toFloat(), innerCornerSize);
    g.setColour(findColour(DFVLookAndFeel::plotAxesColourId));
    g.drawRoundedRectangle(innerRect.toFloat(), innerCornerSize, 0.25f);
    DFVComponent::paint(g);
}

void ComplexPlaneComponent::updateColours()
{
    lockLabel.setColour(juce::Label::textColourId, findColour(juce::TableHeaderComponent::textColourId));
}
