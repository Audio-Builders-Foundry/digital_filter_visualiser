#pragma once

#include "FilterState.h"
#include "CoefficientsToRoots.h"
#include "DFVComponent.h"

#include <vector>
#include <string>

class CoefficientsComponent final
    : public DFVComponent
    , private juce::TableListBoxModel
    , private juce::ValueTree::Listener
{
public:
    CoefficientsComponent(AudioPluginAudioProcessor*);
    ~CoefficientsComponent();
    void resized() override;

private:
    static CoefficientsToRoots::SolverFn constexpr Solve = QRSolve;

    bool isFeedBackSynchronized = true;
    bool isFeedForwardSynchronized = true;
    bool internalRootProcessing = false; // variable that is used to separate occasions when updating of the filterstate happens due to 1) manual edits of roots in complex plane, and 2) internal reconfiguration of filterstate (addition and removal of roots) as a result of manual coefficient edits.
    std::vector<double> ffcoeffs;
    std::vector<double> fbcoeffs;
    std::vector<double> ffcoeffsLastSync;
    std::vector<double> fbcoeffsLastSync;
    juce::TableListBox coeffTable;
    juce::TextButton recalculateButton;
    juce::Label gainScaleLabel;
    AudioPluginAudioProcessor* processor;

    void toggleCollapseExpand();
    void updateCoeffTable(bool resetLabel = true);
    void onCellChanged(int row, int col, double value);
    void updateFilterState();
    static juce::String valueToString(const double value);

    // override juce::TableListBox
    int getNumRows() override;
    void paintRowBackground(juce::Graphics&, int , int, int, bool) override;
    void paintCell(juce::Graphics&, int , int, int, int, bool) override; // method for updating columns
    juce::Component* refreshComponentForCell(int, int, bool, juce::Component*) override; // method for creating/updating single cells

    // override juce::ValueTree::Listener
    void valueTreePropertyChanged (juce::ValueTree&, const juce::Identifier&) override;
    void valueTreeChildAdded (juce::ValueTree&, juce::ValueTree&) override;
    void valueTreeChildRemoved (juce::ValueTree&, juce::ValueTree&, int) override;
    // will be used for single cell edits
    // void sendPropertyChangeMessage (const Identifier& property);

    class CoeffTableHeader
        : public juce::TableHeaderComponent
    {
    public:
        // NOTE(ry): columns are not clickable
        // TODO(ry): make columns not highlight on mouse hover, since they are not clickable
	    void columnClicked(int, juce::ModifierKeys const &) override {}
    };
};
