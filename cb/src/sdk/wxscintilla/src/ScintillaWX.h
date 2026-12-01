////////////////////////////////////////////////////////////////////////////
// Name:        src/stc/ScintillaWX.h
// Purpose:     A wxWidgets implementation of Scintilla.  A class derived
//              from ScintillaBase that uses the "wx platform" defined in
//              PlatWX.cpp.  This class is one end of a bridge between
//              the wx world and the Scintilla world.  It needs a peer
//              object of type wxScintilla to function.
//
// Author:      Robin Dunn
//
// Created:     13-Jan-2000
// Copyright:   (c) 2000 by Total Control Software
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef __ScintillaWX_h__
#define __ScintillaWX_h__
#ifdef __WXMSW__
#include <winsock2.h>
#endif
#include "wx/defs.h"

//----------------------------------------------------------------------

#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <map>
#include <algorithm>
#include <stdexcept>

// These are all Scintilla headers
#include "ScintillaTypes.h"
#include "Geometry.h"
#include "Platform.h"
#include "ScintillaMessages.h"
#include "ScintillaStructures.h"
#include "Position.h"
#include "UniqueString.h"
#include "SplitVector.h"
#include "Partitioning.h"
#include "RunStyles.h"
#include "Scintilla.h"
#include "Debugging.h"
#include "ParallelSupport.h"
#include "ILoader.h"
//#include "ScintillaWidget.h"
#ifdef SCI_LEXER
#include "SciLexer.h"
#include "PropSetSimple.h"
#include "ILexer.h"
#include "LexerModule.h"
#include "LexAccessor.h"
#include "Accessor.h"
#include "WordList.h"
#endif
#include "ContractionState.h"
#include "CellBuffer.h"
#include "CallTip.h"
#include "KeyMap.h"
#include "Indicator.h"
#include "XPM.h"
#include "LineMarker.h"
#include "Style.h"
#include "AutoComplete.h"
#include "ViewStyle.h"
#include "CharClassify.h"
#include "Decoration.h"
#include "CaseFolder.h"
#include "Document.h"
#include "Selection.h"
#include "PositionCache.h"
#include "EditModel.h"
#include "MarginView.h"
#include "EditView.h"
#include "Editor.h"
#include "PropSetSimple.h"
#include "ScintillaBase.h"

#define SCI_UNSUPPORTED_LEGACY_MESSAGE 0x7ffffffe
#ifndef SCI_GETSTYLEAT
#define SCI_GETSTYLEAT SCI_GETSTYLEINDEXAT
#endif
#ifndef SCI_SETCHANGECOLLECTION
#define SCI_SETCHANGECOLLECTION SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETCHANGEDLINE
#define SCI_GETCHANGEDLINE SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETSTYLEDTEXT
#define SCI_GETSTYLEDTEXT SCI_GETSTYLEDTEXTFULL
#endif
#ifndef SCI_MARKERSETFORE
#define SCI_MARKERSETFORE SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_MARKERSETBACK
#define SCI_MARKERSETBACK SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_MARKERSETBACKSELECTED
#define SCI_MARKERSETBACKSELECTED SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_MARKERSETALPHA
#define SCI_MARKERSETALPHA SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETSELFORE
#define SCI_SETSELFORE SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETSELBACK
#define SCI_SETSELBACK SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETSELALPHA
#define SCI_GETSELALPHA SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETSELALPHA
#define SCI_SETSELALPHA SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETCARETFORE
#define SCI_SETCARETFORE SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETWHITESPACEFORE
#define SCI_SETWHITESPACEFORE SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETWHITESPACEBACK
#define SCI_SETWHITESPACEBACK SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETSTYLEBITS
#define SCI_SETSTYLEBITS SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETSTYLEBITS
#define SCI_GETSTYLEBITS SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETMAXLINESTATE
#define SCI_GETMAXLINESTATE SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETCARETLINEVISIBLE
#define SCI_GETCARETLINEVISIBLE SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETCARETLINEVISIBLE
#define SCI_SETCARETLINEVISIBLE SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETCARETLINEBACK
#define SCI_GETCARETLINEBACK SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETCARETLINEBACK
#define SCI_SETCARETLINEBACK SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETCARETFORE
#define SCI_GETCARETFORE SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_FINDTEXT
#define SCI_FINDTEXT SCI_FINDTEXTFULL
#endif
#ifndef SCI_FORMATRANGE
#define SCI_FORMATRANGE SCI_FORMATRANGEFULL
#endif
#ifndef SCI_GETTEXTRANGE
#define SCI_GETTEXTRANGE SCI_GETTEXTRANGEFULL
#endif
#ifndef SCI_GETTWOPHASEDRAW
#define SCI_GETTWOPHASEDRAW SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETTWOPHASEDRAW
#define SCI_SETTWOPHASEDRAW SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETHOTSPOTACTIVEFORE
#define SCI_SETHOTSPOTACTIVEFORE SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETHOTSPOTACTIVEFORE
#define SCI_GETHOTSPOTACTIVEFORE SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETHOTSPOTACTIVEBACK
#define SCI_SETHOTSPOTACTIVEBACK SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETHOTSPOTACTIVEBACK
#define SCI_GETHOTSPOTACTIVEBACK SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETCARETLINEBACKALPHA
#define SCI_SETCARETLINEBACKALPHA SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETCARETLINEBACKALPHA
#define SCI_GETCARETLINEBACKALPHA SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETADDITIONALSELFORE
#define SCI_SETADDITIONALSELFORE SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETADDITIONALSELBACK
#define SCI_SETADDITIONALSELBACK SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETADDITIONALSELALPHA
#define SCI_SETADDITIONALSELALPHA SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETADDITIONALSELALPHA
#define SCI_GETADDITIONALSELALPHA SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_SETADDITIONALCARETFORE
#define SCI_SETADDITIONALCARETFORE SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETADDITIONALCARETFORE
#define SCI_GETADDITIONALCARETFORE SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETPROPERTYEXPANDED
#define SCI_GETPROPERTYEXPANDED SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif
#ifndef SCI_GETSTYLEBITSNEEDED
#define SCI_GETSTYLEBITSNEEDED SCI_UNSUPPORTED_LEGACY_MESSAGE
#endif

using namespace Scintilla;
using namespace Scintilla::Internal;

#ifdef __WXMSW__
#include <wx/msw/wrapwin.h>                     // HBITMAP
#endif
#if wxUSE_DRAG_AND_DROP
#include <wx/dnd.h>
#include <wx/timer.h>
#endif

/* C::B begin */
#ifndef wxOVERRIDE
    #define wxOVERRIDE override
#endif // wxOVERRIDE
/* C::B end */

// Define this if there is a standard clipboard format for rectangular
// text selection under the current platform.
#if defined(__WXMSW__) || defined(__WXGTK__)
    #define wxHAVE_SCI_RECT_FORMAT
#endif

//----------------------------------------------------------------------


class WXDLLIMPEXP_FWD_CORE wxDC;
class wxScintilla;           // forward
class ScintillaWX;
class wxSCITimer;
class SurfaceData;

//----------------------------------------------------------------------
// Helper classes

#if wxUSE_DRAG_AND_DROP
class wxSCIDropTarget : public wxTextDropTarget {
public:
    void SetScintilla(ScintillaWX* swx) {
        m_swx = swx;
    }

    bool OnDropText(wxCoord x, wxCoord y, const wxString& data) wxOVERRIDE;
    wxDragResult OnEnter(wxCoord x, wxCoord y, wxDragResult def) wxOVERRIDE;
    wxDragResult OnDragOver(wxCoord x, wxCoord y, wxDragResult def) wxOVERRIDE;
    void OnLeave() wxOVERRIDE;

private:
    ScintillaWX* m_swx;
};
#endif

//----------------------------------------------------------------------

class ScintillaWX : public ScintillaBase {
public:

    ScintillaWX(wxScintilla* win);
    ~ScintillaWX();

    // base class virtuals
    virtual void Initialise() noexcept wxOVERRIDE;
    virtual void Finalise() noexcept wxOVERRIDE;
    virtual void StartDrag() wxOVERRIDE;
    virtual bool SetIdle(bool on) noexcept wxOVERRIDE;
    virtual void SetMouseCapture(bool on) noexcept wxOVERRIDE;
    virtual bool HaveMouseCapture() const noexcept wxOVERRIDE;
    virtual void ScrollText(Sci::Line linesToMove) wxOVERRIDE;
    virtual void SetVerticalScrollPos() wxOVERRIDE;
    virtual void SetHorizontalScrollPos() wxOVERRIDE;
    virtual bool ModifyScrollBars(Sci::Line nMax, Sci::Line nPage) wxOVERRIDE;
    virtual void Copy(bool asBinary) const wxOVERRIDE;
    virtual void Paste(bool asBinary) wxOVERRIDE;
    virtual void CopyToClipboard(const SelectionText &selectedText) const wxOVERRIDE;

    virtual void SCICALL CreateCallTipWindow(PRectangle rc) noexcept wxOVERRIDE;
#if SCI_EnablePopupMenu
    virtual void AddToPopUp(const char *label, int cmd = 0, bool enabled = true) const noexcept wxOVERRIDE;
#endif

    virtual sptr_t DefWndProc(Scintilla::Message iMessage,
                              Scintilla::uptr_t wParam,
                              Scintilla::sptr_t lParam) wxOVERRIDE;
    virtual sptr_t WndProc(Scintilla::Message iMessage,
                           Scintilla::uptr_t wParam,
                           Scintilla::sptr_t lParam) wxOVERRIDE;

    virtual void NotifyChange() const noexcept wxOVERRIDE;
    virtual void NotifyParent(Scintilla::NotificationData &scn) const noexcept wxOVERRIDE;
    virtual void NotifyCaretMove() const noexcept wxOVERRIDE;
    virtual void UpdateBaseElements() noexcept wxOVERRIDE;
    virtual std::string CaseMapString(const std::string &text, CaseMapping caseMapping) const wxOVERRIDE;
    virtual bool ValidCodePage(int codePage) const noexcept wxOVERRIDE;
    virtual std::string UTF8FromEncoded(std::string_view encoded) const wxOVERRIDE;
    virtual std::string EncodedFromUTF8(std::string_view utf8) const wxOVERRIDE;

    virtual void CancelModes() noexcept wxOVERRIDE;

    virtual void UpdateSystemCaret() wxOVERRIDE;
    virtual bool FineTickerRunning(TickReason reason) const noexcept wxOVERRIDE;
    virtual void FineTickerStart(TickReason reason, int millis, int tolerance) noexcept wxOVERRIDE;
    virtual void FineTickerCancel(TickReason reason) noexcept wxOVERRIDE;

    // Event delegates
    void DoPaint(wxDC* dc, wxRect rect);
    void DoHScroll(int type, int pos);
    void DoVScroll(int type, int pos);
    void DoSize(int width, int height);
    void DoLoseFocus();
    void DoGainFocus();
    void DoSysColourChange();
    void DoLeftButtonDown(Point pt, unsigned int curTime, bool shift, bool ctrl, bool alt);
    void DoRightButtonDown(Point pt, unsigned int curTime, bool shift, bool ctrl, bool alt);
    void DoLeftButtonUp(Point pt, unsigned int curTime, bool ctrl);
    void DoLeftButtonMove(Point pt);
    void DoMiddleButtonUp(Point pt);
/* C::B begin */
#if !wxCHECK_VERSION(3, 0, 0)
    enum wxMouseWheelAxis
    {
        wxMOUSE_WHEEL_VERTICAL,
        wxMOUSE_WHEEL_HORIZONTAL
    };
#endif
/* C::B end */
    void DoMouseWheel(wxMouseWheelAxis axis, int rotation, int delta,
                      int linesPerAction, int columnsPerAction,
                      bool ctrlDown, bool isPageScroll);
    void DoAddChar(int key);
    int  DoKeyDown(const wxKeyEvent& event, bool* consumed);
    void DoOnIdle(wxIdleEvent& evt);

#if wxUSE_DRAG_AND_DROP
    bool DoDropText(long x, long y, const wxString& data);
    wxDragResult DoDragEnter(wxCoord x, wxCoord y, wxDragResult def);
    wxDragResult DoDragOver(wxCoord x, wxCoord y, wxDragResult def);
    void DoDragLeave();
#endif

    void DoCommand(int ID);
    bool DoContextMenu(Point pt);
    void DoOnListBox();
    void DoMouseCaptureLost();


    // helpers
    void FullPaint();
    void FullPaintDC(wxDC* dc);
    bool CanPaste() const noexcept wxOVERRIDE;
    void DoScrollToLine(int line);
    void DoScrollToColumn(int column);
    void ClipChildren(wxDC& dc, PRectangle rect);
    void SetUseAntiAliasing(bool useAA);
    bool GetUseAntiAliasing();
    SurfaceData* GetSurfaceData() const {return m_surfaceData;}
    void SetPaintAbandoned() { paintState = PaintState::abandoned; }
    void DoMarkerDefineBitmap(int markerNumber, const wxBitmap& bmp);
    void DoRegisterImage(int type, const wxBitmap& bmp);

private:
    bool                capturedMouse;
    bool                focusEvent;
    wxScintilla*        stc;

    typedef std::map<TickReason, wxSCITimer*> TimersHash;
    TimersHash          timers;

#if wxUSE_DRAG_AND_DROP
    wxSCIDropTarget*    dropTarget;
    wxDragResult        dragResult;
#endif

    int                 wheelVRotation;
    int                 wheelHRotation;
    SurfaceData*        m_surfaceData;

    // For use in creating a system caret
    bool HasCaretSizeChanged();
    bool CreateSystemCaret();
    bool DestroySystemCaret();

    static sptr_t DirectFunction(ScintillaWX* swx, unsigned int iMessage,
                                 uptr_t wParam, sptr_t lParam);
#ifdef __WXMSW__
    HBITMAP sysCaretBitmap;
    int sysCaretWidth;
    int sysCaretHeight;
#endif

#ifdef wxHAVE_SCI_RECT_FORMAT
    // The presence of this format on the clipboard indicates that the text is
    // a rectangular (and not the default linear) selection.
    wxDataFormat m_clipRectTextFormat;
#endif

    friend class wxSCICallTip;
    friend class wxSCITimer; // To get access to TickReason declaration
};

//----------------------------------------------------------------------
#endif
