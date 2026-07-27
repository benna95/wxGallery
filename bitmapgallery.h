#pragma once

#include <wx/wx.h>
#include <wx/graphics.h>
#include <wx/dcbuffer.h>
#include <wx/timer.h>

#include <vector>

enum class Direzione: int
{
    Avanti = 0,
    Indietro
};

#define _ANIMATOR 1

#ifdef _ANIMATOR
#include "animator.h"
#endif
#include "animatedvalue.h"

class BitmapGallery : public wxWindow
{
public:
    BitmapGallery(wxWindow* parent,
        wxWindowID id = wxID_ANY,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = 0);

    ~BitmapGallery();

    void OnPaint(wxPaintEvent& evt);
    void OnTimer(wxTimerEvent& evt);
    void Start(int);
    void DrawBitmaps(wxGraphicsContext* gc, const wxSize& clientSize);
    void DrawDots(wxGraphicsContext* gc, const wxSize& clientSize,
        int dotCount, int dotRadius, int dotSpacing);

    void AnimateToPrevious();
    void AnimateToNext();
#if _ANIMATOR
    void StartAnimation(double offsetStart, double offsetTarget, int indexTarget);
#endif

    std::vector<wxBitmap> bitmaps;
    int indice_immagine = 0;
    int next_indice_immagine = 0;

private:

    bool frecciaSX = false;
    bool frecciaDX = false;
    wxTimer timer;
    Direzione direzione;

    

#if _ANIMATOR
    Animator animator;
public:
    double coeff_normalizzato = 0;
#endif
};