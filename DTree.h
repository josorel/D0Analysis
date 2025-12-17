class DTree {
public:
    TTree* tree;

    Int_t Dsize;
    Float_t Dmass[500];
    Float_t Dphi[500];
    Float_t Dy[500];
    Int_t RunNo;
    Int_t LumiNo;
    Int_t EvtNo;
    
    DTree(TFile* f) {
        tree = (TTree*)f->Get("Dfinder/ntDkpipi");
        Init();
    }

    void Init() {
        tree->SetBranchAddress("Dsize", &Dsize);
        tree->SetBranchAddress("Dmass", Dmass);
        tree->SetBranchAddress("Dphi", Dphi);
        tree->SetBranchAddress("Dy", Dy);
        tree->SetBranchAddress("RunNo", &RunNo);
        tree->SetBranchAddress("LumiNo", &LumiNo);
        tree->SetBranchAddress("EvtNo", &EvtNo);
    }

    void GetEntry(Long64_t i) { tree->GetEntry(i); }
};