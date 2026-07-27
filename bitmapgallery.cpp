#include "bitmapgallery.h"

BitmapGallery::BitmapGallery(wxWindow *parent,
                             wxWindowID id,
                             const wxPoint &pos,
                             const wxSize &size,
                             long style)
    : wxWindow(parent, id, pos, size, wxFULL_REPAINT_ON_RESIZE | style)
{
    SetBackgroundStyle(wxBG_STYLE_PAINT);

    Bind(wxEVT_PAINT, &BitmapGallery::OnPaint, this);

    timer.SetOwner(this);
    Bind(wxEVT_TIMER, &BitmapGallery::OnTimer, this);
    direzione = Direzione::Avanti;
}

void BitmapGallery::OnPaint(wxPaintEvent &evt)
{
    wxAutoBufferedPaintDC dc(this);
    dc.Clear();

    wxGraphicsContext *gc = wxGraphicsContext::Create(dc);

    if (gc && bitmaps.size() > 0)
    {
        const wxSize BitmapGallerySize = GetClientSize();

        DrawBitmaps(gc, BitmapGallerySize);

        const int dotRadius = FromDIP(4);
        const int dotSpacing = FromDIP(6);
        const int dotCount = bitmaps.size();

        if (dotCount > 1)
        {
            DrawDots(gc, BitmapGallerySize, dotCount, dotRadius, dotSpacing);
        }
    }

    delete gc;
}

void BitmapGallery::OnTimer(wxTimerEvent& evt)
{
    //std::cout << "evento registrato\n";
    //std::cout << "indice_immagine pre: " << indice_immagine << std::endl;

    /*controllo il verso */
    if (indice_immagine == bitmaps.size() - 1)
    {
        direzione = Direzione::Indietro;
    }
    else if(indice_immagine == 0 && direzione == Direzione::Indietro)
    {
        direzione = Direzione::Avanti;
    }
    /*controllo il verso */

    switch (direzione)
    {
    case Direzione::Avanti:
        AnimateToNext();
        break;
    case Direzione::Indietro:
        AnimateToPrevious();
        break;
    }

    //std::cout << "indice_immagine post: " << next_indice_immagine << std::endl;
}

void BitmapGallery::DrawBitmaps(wxGraphicsContext *gc, const wxSize &clientSize)
{
    const auto originalTransform = gc->GetTransform();
    const wxSize dipClientSize = ToDIP(clientSize);

    wxPoint origin = wxPoint(0, 0);

    origin.x += -FromDIP(dipClientSize.GetWidth()) * indice_immagine;

    gc->Translate(origin.x, origin.y);

#if _ANIMATOR
    if (animator.IsRunning())
    {   
		// se sono qui dentro significa che sto animando la transizione tra due immagini
        gc->Translate(-FromDIP(dipClientSize.GetWidth()) * coeff_normalizzato, 0);
    }
#endif

    int index = 0;
    // ciclo per disegnare tutte le immagini, anche se ne viene mostrata solo una alla volta
    for (const auto &bitmap : bitmaps)
    {
        const wxSize bmpSize = bitmap.GetSize();

        double imageW = bmpSize.GetWidth();
        double imageH = bmpSize.GetHeight();

        double scaleX = dipClientSize.GetWidth() / imageW;

        imageW *= scaleX;
        imageH *= scaleX;

        double bitmapX = dipClientSize.GetWidth() / 2 - imageW / 2;
        double bitmapY = dipClientSize.GetHeight() / 2 - imageH / 2;

        gc->Clip(0, 0, FromDIP(dipClientSize.GetWidth()), FromDIP(dipClientSize.GetHeight()));

		// mi posiziono in (bitmapX, bitmapY) e disegno l'immagine con le dimensioni calcolate
        gc->DrawBitmap(bitmap, FromDIP(bitmapX), FromDIP(bitmapY), FromDIP(imageW), FromDIP(imageH));

        gc->ResetClip();

        // sposto la trasformazione per disegnare la prossima immagine
        // altrimenti tutte le immagini verrebbero disegnate nella stessa posizione
        gc->Translate(FromDIP(dipClientSize.GetWidth()), 0);
    }

    // ripristino della trasformazione originale
    gc->SetTransform(originalTransform);
}

void BitmapGallery::DrawDots(wxGraphicsContext *gc,
                             const wxSize &clientSize,
                             int dotCount,
                             int dotRadius,
                             int dotSpacing)
{
    const auto currentTransform = gc->GetTransform();

	// calcolo la larghezza totale dei cerchi e degli spazi tra di essi
    const int dotsWidth = dotCount * dotRadius * 2 + (dotCount - 1) * dotSpacing;

	// sposto origine di disegno a sinistra di met� della larghezza 
    // totale dei cerchi e in alto di un raggio del cerchio
    wxPoint t1 = { -dotsWidth / 2, -dotRadius };

    // sposto origina al centro di X e quasi in fondo di Y;
    wxPoint t2 = { clientSize.GetWidth() / 2,
                  clientSize.GetHeight() - dotRadius * 4 };


    gc->Translate(t1);
    gc->Translate(t2);

    for (int i = 0; i < dotCount; i++)
    {
        gc->SetPen(*wxTRANSPARENT_PEN);

        gc->SetBrush(wxBrush(
            i == indice_immagine
                ? wxColor(255, 255, 255)
                : wxColor(255, 255, 255, 64)));

        gc->DrawEllipse(0, 0, dotRadius * 2, dotRadius * 2);

		// sposto origine verso destra per disegnare il prossimo cerchio
        gc->Translate(dotRadius * 2 + dotSpacing, 0);
    }

    gc->SetTransform(currentTransform);
}

void BitmapGallery::Start(int duration)
{
    timer.Start(duration);
}


void BitmapGallery::AnimateToPrevious()
{
#if _ANIMATOR
    if (animator.IsRunning() || indice_immagine <= 0)
        return;
    
    next_indice_immagine = indice_immagine - 1;
    StartAnimation(0.0, -1.0, next_indice_immagine);
#else
    if (indice_immagine <= 0)
        return;
    else
    {
        indice_immagine--;
    }
#endif
}

void BitmapGallery::AnimateToNext()
{
#if _ANIMATOR
    if (animator.IsRunning() || indice_immagine >= bitmaps.size() - 1)
        return;

    next_indice_immagine = indice_immagine + 1;
    StartAnimation(0.0, 1.0, next_indice_immagine);
    
#else
    if (indice_immagine >= bitmaps.size() - 1)
        return;
    else
    {
        indice_immagine++;
    }
#endif
}
#if _ANIMATOR
void BitmapGallery::StartAnimation(double startValue, double endValue, int indice)
{
    auto onUpdate =
        [this](AnimatedValue *, double, double value)
    {
        this->coeff_normalizzato = value;
    };

    AnimatedValue OffsetLungoX{startValue, endValue, onUpdate, "xOffset", AnimatedValue::EaseInOutCubic};

    animator.SetAnimatedValues({ OffsetLungoX });

    std::function<void()> OnIteration = [this]() {
        this->Refresh();
        };

    animator.SetOnIteration(OnIteration);

    std::function<void()> OnStop = [this, indice]() {
        this->indice_immagine = indice;
        this->coeff_normalizzato = 0;
        this->Refresh();
        };

    animator.SetOnStop(OnStop);

    // durata animazione
    animator.Start(2000);
}
#endif


BitmapGallery::~BitmapGallery()
{
    timer.Stop();
}