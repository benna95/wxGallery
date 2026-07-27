
#include <wx/wx.h>

#include "bitmapgallery.h"

class MyApp : public wxApp
{
public:
    virtual bool OnInit();
};

wxIMPLEMENT_APP_CONSOLE(MyApp);

class MyFrame : public wxFrame
{
public:
    MyFrame(const wxString &title, const wxPoint &pos, const wxSize &size);
};

bool MyApp::OnInit()
{
    wxInitAllImageHandlers();
    MyFrame *frame = new MyFrame("wxGallery", wxDefaultPosition, wxDefaultSize);
    frame->Show(true);
    return true;
}

MyFrame::MyFrame(const wxString &title, const wxPoint &pos, const wxSize &size)
    : wxFrame(nullptr, wxID_ANY, title, pos, size)
{
    
    auto gallery = new BitmapGallery(this);

    wxMenu *menuFile = new wxMenu;
    menuFile->Append(wxID_OPEN, "&Open...\tCtrl-O", "Open a file");

    wxMenuBar *menuBar = new wxMenuBar;
    menuBar->Append(menuFile, "&File");

    this->SetMenuBar(menuBar);

    this->Bind(
        wxEVT_MENU, [=](wxCommandEvent &evt)
        {
            wxFileDialog openFileDialog(this, "Open image", "", "",
                                        "Image files (*.png;*.jpeg;*.jpg)|*.png;*.jpeg;*.jpg", wxFD_OPEN | wxFD_FILE_MUST_EXIST | wxFD_MULTIPLE);
            if (openFileDialog.ShowModal() == wxID_CANCEL)
                return;

            wxArrayString paths;
            openFileDialog.GetPaths(paths);

            std::vector<wxBitmap> bitmaps;
            bitmaps.reserve(paths.size());
            for (auto &path : paths)
            {
                bitmaps.emplace_back(wxImage(path));
            }

            gallery->bitmaps = bitmaps;
            gallery->Start(5000);
            gallery->Refresh(); 
        },
        wxID_OPEN);
}
