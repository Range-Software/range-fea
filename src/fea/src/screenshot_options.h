#ifndef SCREENSHOT_OPTIONS_H
#define SCREENSHOT_OPTIONS_H

//! Parts of the model view that can be left out of a screenshot.
struct ScreenShotOptions
{
    //! Make the background transparent.
    bool removeBackground = false;
    //! Leave out the entity list and the zoom / action information.
    bool removeInfoBoxes = false;
    //! Leave out the results value ranges.
    bool removeValueRanges = false;
    //! Leave out the local axis in the bottom left corner.
    bool removeLocalAxis = false;
    //! Leave out the global axis drawn at the model origin.
    bool removeGlobalAxis = false;
    //! Leave out the model dimensions.
    bool removeModelDimensions = false;
    //! Crop the image to the smallest size holding everything that is not transparent.
    //! Applies only when the background is removed.
    bool cropToContent = false;
};

#endif // SCREENSHOT_OPTIONS_H
