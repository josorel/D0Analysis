#include "tTree.h"
#include "DTree.h"
#include <TH3D.h>


#include "THStack.h"
#include "TLegend.h"
#include "TRandom3.h"
#include "TColor.h"
#include "TLatex.h"
#include "TStyle.h"

// ===================================================================
// === THE PLOTTING FUNCTION (MC ONLY) ===
// This function takes 5 MC histograms and plots them as a stack.
// ===================================================================
void plot_normalized_histogram(
    TH1D *h_bb,  // Top component (red)
    TH1D *h_b,   // (blue)
    TH1D *h_cc,  // (orange)
    TH1D *h_c,   // (green)
    TH1D *h_uds  // Bottom component (cyan)
) {
    // --- 1. Setup Canvas and Style ---
    TCanvas *c1 = new TCanvas("c1", "Stacked Plot", 800, 600);
    gStyle->SetOptStat(0); // Turn off the statistics box

    // --- 2. Set Styles for MC Components ---
    // (Matching the original image)
    // h_bb->SetFillColor(kRed - 7);
    h_bb->SetLineColor(kBlack);
    h_bb->SetMarkerColor(kRed - 7);
    h_bb->SetMarkerStyle(kFullCircle);
    h_bb->SetLineWidth(2);
    // h_bb->SetFillStyle(0);

    // h_b->SetFillColor(kOrange - 3);
    h_b->SetLineColor(kOrange - 3);
    h_b->SetMarkerColor(kOrange - 3);
    h_b->SetMarkerStyle(kFullSquare);
    h_bb->SetLineWidth(2);
    // h_b->SetFillStyle(0);

    // h_cc->SetFillColor(kBlue - 7);
    h_cc->SetLineColor(kBlue - 7);
    h_cc->SetMarkerStyle(kFullTriangleUp); // 22
    h_cc->SetMarkerColor(kBlue - 7);
    h_bb->SetLineWidth(2);
    // h_cc->SetFillStyle(0);

    // h_c->SetFillColor(kCyan);
    h_c->SetLineColor(kCyan);
    h_c->SetMarkerStyle(kFullTriangleDown); // 23
    h_c->SetMarkerColor(kCyan);
    h_c->SetLineWidth(2);
    // h_c->SetFillStyle(0);

    // h_uds->SetFillColor(kGreen - 3);
    h_uds->SetLineColor(kGreen - 3);
    h_uds->SetMarkerStyle(kFullDiamond); // 33
    h_uds->SetMarkerColor(kGreen - 3);
    h_uds->SetLineWidth(2);
    // h_uds->SetFillStyle(0);

    for (int i = 0; i <= h_bb->GetNbinsX() + 1; ++i) {
        h_bb->SetBinError(i, 0);
        h_b->SetBinError(i, 0);
        h_cc->SetBinError(i, 0);
        h_c->SetBinError(i, 0);
        h_uds->SetBinError(i, 0);
    }

    // --- 3. Find the Maximum Y-value ---
    // We need to check all histograms to set the Y-axis range correctly.
    double yMax = 0;
    if (h_bb->GetMaximum() > yMax)  yMax = h_bb->GetMaximum();
    if (h_b->GetMaximum() > yMax)   yMax = h_b->GetMaximum();
    if (h_cc->GetMaximum() > yMax)  yMax = h_cc->GetMaximum();
    if (h_c->GetMaximum() > yMax)   yMax = h_c->GetMaximum();
    if (h_uds->GetMaximum() > yMax) yMax = h_uds->GetMaximum();

    // --- 4. Draw the Histograms ---
    // We are NOT using THStack.
    // Draw the first histogram to set the axes.
    // "HIST" draws the line, "L" can be added for clarity.
    h_uds->Draw("HIST L");
    h_uds->SetMinimum(0.0);
    h_uds->SetMaximum(yMax * 1.4); // Set 25% headroom

    // Set titles on the stack's axes
    h_uds->GetXaxis()->SetTitle("pT_{jet} [GeV]");
    // hs->GetYaxis()->SetTitle("Dimuon Jets");
    h_uds->GetYaxis()->SetTitle("Normalized Entries / Bin Width");

    // Draw the other histograms on top
    // h_uds->Draw("P0 SAME");
    h_c->Draw("HIST L SAME");
    // h_c->Draw("P0 SAME");
    h_cc->Draw("HIST L SAME");
    // h_cc->Draw("P0 SAME");
    h_b->Draw("HIST L SAME");
    // h_b->Draw("P0 SAME");
    h_bb->Draw("HIST L SAME");
    // h_bb->Draw("P0 SAME");

    // --- 5. Create the Legend ---
    TLegend *leg = new TLegend(0.15, 0.65, 0.45, 0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->SetTextFont(42);
    leg->SetTextSize(0.035);

    // Add entries using the histogram titles (top to bottom)
    leg->AddEntry(h_bb, h_bb->GetTitle(), "l");
    leg->AddEntry(h_b, h_b->GetTitle(), "l");
    leg->AddEntry(h_cc, h_cc->GetTitle(), "l");
    leg->AddEntry(h_c, h_c->GetTitle(), "l");
    leg->AddEntry(h_uds, h_uds->GetTitle(), "l");
    leg->Draw();

    // --- 6. Add Supplementary Text ---
    TLatex *latex = new TLatex();
    latex->SetNDC();
    latex->SetTextFont(62);
    latex->SetTextSize(0.03);
    latex->DrawLatex(0.15, 0.91, "CMS #it{Work in progress}");

    latex->SetTextFont(42);
    latex->SetTextSize(0.04);
    latex->DrawLatex(0.65, 0.91, "2017 pp 5.02 TeV");

    // --- 7. Add Side Text for Requirements ---
    // We re-use the same 'latex' object
    latex->SetTextFont(42); // Regular font
    latex->SetTextSize(0.035); // Smaller font size, similar to legend

    // Define starting position
    double x_pos = 0.55; // X-position for the text block
    double y_start = 0.82; // Y-position for the first line
    double y_step = 0.05;  // Vertical gap between lines

    // Draw each line of text
    // latex->DrawLatex(x_pos, y_start, "#mu#mu-tagged jets");
    // latex->DrawLatex(x_pos, y_start - y_step, "PN bb tag > 0.1");
    // latex->DrawLatex(x_pos, y_start - y_step, "#mu p_{T} > 3.5 GeV");
    // latex->DrawLatex(x_pos, y_start - (2*y_step), "#DeltaR(#mu, jet) < 0.3");
    // latex->DrawLatex(x_pos, y_start - (3*y_step), "|D_{xy}^{#mu1}| > 0.005, |D_{xy}^{#mu2}| > 0.005");
    // latex->DrawLatex(x_pos, y_start - (4*y_step), "#mu^{+}#mu^{-} pairs only");
    
    // --- 8. Update and Save ---
    c1->Update();
}

void plot_stacked_histogram(
    TH1D *h_bb,  // Top component (red)
    TH1D *h_b,   // (blue)
    TH1D *h_cc,  // (orange)
    TH1D *h_c,   // (green)
    TH1D *h_uds  // Bottom component (cyan)
) {
    // --- 1. Setup Canvas and Style ---
    TCanvas *c1 = new TCanvas("c1", "Stacked Plot", 800, 600);
    gStyle->SetOptStat(0); // Turn off the statistics box

    // --- 2. Set Styles for MC Components ---
    // (Matching the original image)
    h_bb->SetFillColor(kRed - 7);
    h_bb->SetLineColor(kBlack);
    h_bb->SetFillStyle(1001);

    h_b->SetFillColor(kOrange - 3);
    h_b->SetLineColor(kBlack);
    h_b->SetFillStyle(1001);

    h_cc->SetFillColor(kBlue - 7);
    h_cc->SetLineColor(kBlack);
    h_cc->SetFillStyle(1001);

    h_c->SetFillColor(kCyan);
    h_c->SetLineColor(kBlack);
    h_c->SetFillStyle(1001);

    h_uds->SetFillColor(kGreen - 3);
    h_uds->SetLineColor(kBlack);
    h_uds->SetFillStyle(1001);

    // --- 3. Create and Fill the THStack ---
    THStack *hs = new THStack("hs", ""); // Title is blank

    // Add them in the order you want them stacked (bottom to top)
    hs->Add(h_uds);
    hs->Add(h_c);
    hs->Add(h_cc);
    hs->Add(h_b);
    hs->Add(h_bb); // This will be on top

    // --- 4. Draw the Stack ---
    hs->Draw("HIST"); // Draw the filled "bar chart"

    // Set titles on the stack's axes
    hs->GetXaxis()->SetTitle("pT_{jet} [GeV]");
    hs->GetYaxis()->SetTitle("Dimuon Jets");
    // hs->GetYaxis()->SetTitle("Normalized Entries / Bin Width");

    // Adjust Y-axis range to give headroom
    hs->SetMaximum(hs->GetMaximum() * 1.5); // 25% headroom

    // --- 5. Create the Legend ---
    TLegend *leg = new TLegend(0.15, 0.65, 0.45, 0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->SetTextFont(42);
    leg->SetTextSize(0.035);

    // Add entries using the histogram titles (top to bottom)
    leg->AddEntry(h_bb, h_bb->GetTitle(), "f");
    leg->AddEntry(h_b, h_b->GetTitle(), "f");
    leg->AddEntry(h_cc, h_cc->GetTitle(), "f");
    leg->AddEntry(h_c, h_c->GetTitle(), "f");
    leg->AddEntry(h_uds, h_uds->GetTitle(), "f");
    leg->Draw();

    // --- 6. Add Supplementary Text ---
    TLatex *latex = new TLatex();
    latex->SetNDC();
    latex->SetTextFont(62);
    latex->SetTextSize(0.03);
    latex->DrawLatex(0.15, 0.91, "CMS #it{Work in progress}");

    latex->SetTextFont(42);
    latex->SetTextSize(0.04);
    latex->DrawLatex(0.65, 0.91, "2017 pp 5.02 TeV");

    // --- 7. Add Side Text for Requirements ---
    // We re-use the same 'latex' object
    latex->SetTextFont(42); // Regular font
    latex->SetTextSize(0.035); // Smaller font size, similar to legend

    // Define starting position
    double x_pos = 0.55; // X-position for the text block
    double y_start = 0.82; // Y-position for the first line
    double y_step = 0.05;  // Vertical gap between lines

    // Draw each line of text
    // latex->DrawLatex(x_pos, y_start, "#mu#mu-tagged jets");
    // latex->DrawLatex(x_pos, y_start - y_step, "60 < p_{T}^{jet} < 120 GeV");
    // latex->DrawLatex(x_pos, y_start - y_step, "PN bb tag > 0.05");
    // latex->DrawLatex(x_pos, y_start - (2*y_step), "#mu p_{T} > 3.5 GeV");
    // latex->DrawLatex(x_pos, y_start - (3*y_step), "#DeltaR(#mu, jet) < 0.3");
    // latex->DrawLatex(x_pos, y_start - (4*y_step), "|D_{xy}^{#mu1}/#sigma_{D_{xy}^{#mu1}}| > 2.78, |D_{xy}^{#mu2}/#sigma_{D_{xy}^{#mu2}}| > 2.78");
    // latex->DrawLatex(x_pos, y_start - (4*y_step), "#mu^{+}#mu^{-} pairs only");
    // latex->DrawLatex(x_pos, y_start - (2*y_step), "Same sign muons only");
    
    // --- 8. Update and Save ---
    c1->Update();
}

void NormalizeRows(TH2D* h)
{
    if (!h) {
        std::cerr << "Error: null histogram pointer!" << std::endl;
        return;
    }

    int nX = h->GetNbinsX();
    int nY = h->GetNbinsY();

    for (int j = 1; j <= nY; ++j) { // loop over Y (rows)
        double rowsum = 0.0;

        // compute sum of this row
        for (int i = 1; i <= nX; ++i)
            rowsum += h->GetBinContent(i, j);

        // avoid division by zero
        if (rowsum == 0) continue;

        // normalize each bin in this row
        for (int i = 1; i <= nX; ++i) {
            double val = h->GetBinContent(i, j);
            h->SetBinContent(i, j, val / rowsum);
        }
    }
}


void D0macro()
{   
    // TCanvas *c1 = new TCanvas("c1","c1",600,600);
    // Load tree with class 

    // TFile *_file0 = TFile::Open("/data_CMS/cms/kalipoliti/qcdMC/dijet/aggrTMVA_fixedGenBug/merged_HiForestMiniAOD.root"); 
    // TFile *_file0 = TFile::Open("/data_CMS/cms/kalipoliti/qcdMC/bjet/noAggr_withPNET/merged_HiForestMiniAOD.root"); 
    TFile *_file0 = TFile::Open("HiForestMiniAOD_1999.root"); 
    TString fin_name = "HiForestMiniAOD_1999.root";
    // TString fout_name = "histogramsIdealSvtxDataLowNewBins.root";
    tTree t(fin_name);
    DTree dt(_file0);

    Double_t weight=1;
    Double_t passedBtag=0;
    Double_t total=0;
    Double_t grandTotal=0;

    TH1D *inclusive = new TH1D("discr_particleNet_b (inclusive)","discr_particleNet_b (inclusive)", 200, 0, 1);
    TH1D *Bjets = new TH1D("discr_particleNet_b (B)","discr_particleNet_b (B)", 100, 0, 1);
    TH2D *ConfusionMatrix = new TH2D("Confusion Matrix","Confusion Matrix: No B, B, BB (WP90)", 3, 0, 3, 3,0,3);

    TH1D *inclusive_pt = new TH1D("jtpt (inclusive)","uds", 50, 0, 500);
    TH1D *bb_pt = new TH1D("jtpt (bb)","bb", 50, 0, 500);
    TH1D *b_pt = new TH1D("jtpt (b)","b", 50, 0, 500);
    TH1D *cc_pt = new TH1D("jtpt (cc)","cc", 50, 0, 500);
    TH1D *c_pt = new TH1D("jtpt (c)","c", 50, 0, 500);

    TH1D *DmassDistr = new TH1D("Dmass Distribution","Dmass Distribution", 300, 0, 3);

    t.SetBranchStatus("*", 0);
    std::vector<TString> active_branches = {
        "weight",
        // "HLT_HIAK4PFJet80_v1", "HLT_HIAK4PFJet100_v1", "HLT_HIAK4PFJet60_v1", "HLT_HIAK4PFJet40_v1",
        "nref", "jtpt", "jteta", "lumi", "jtptCh", "discr_particleNet_BvsAll", "discr_particleNet_b", "discr_particleNet_bb","pthat", // reco jet
        "refpt", "refeta", "jtHadFlav", "jtNbHad", "jtNcHad", "jty", "jtphi", //"sjt1Eta", "sjt2Eta", "sjt1Pt", "sjt2Pt",  // gen jet
        "ntrk", "trkPt", "trkMatchSta", "trkJetId", "trkSvtxId", "trkPdgId", "trkEta", "trkPhi", // tracks
        "jtNsvtx", "svtxpt", "svtxJetId", // "Dsize", "Dmass", "Dphi", "Dy", //"svtxm","svtxmcorr","svtxdls", "svtxdls2d", "svtxNtrk", "svtxnormchi2", "svtxpt", // SVs 
    };
    t.SetBranchStatus(active_branches, 1);
    
    std::cout << "Looping over events" << std::endl; 

    cout << "Events: " << t.GetEntries() << endl;
    for (Long64_t ient = 0; ient < t.GetEntries(); ient++) {

        // Print progress
        if (ient % 1000000 == 0) {
            std::cout << "entry nb = " << ient << std::endl;
        }
 
        t.GetEntry(ient);
        dt.GetEntry(ient); 

        // Skip events with no jets or no D candidates
        if (t.nref <= 0 || dt.Dsize <= 0) continue;

        Int_t maxJets = std::min(t.nref, 500);
        Int_t maxD   = std::min(dt.Dsize, 500);

        for (Int_t ijet = 0; ijet < maxJets; ijet++) {
            // Check that jet indices are in bounds
            if (ijet >= 1000) continue; // assuming jtpt, jtphi, jty arrays have size 1000

            for (Int_t nD = 0; nD < maxD; nD++) {
                // Check that D indices are in bounds
                if (nD >= 1000) continue; // assuming Dmass, Dphi, Dy arrays have size 1000

                // Optional: check for NaN values
                if (std::isnan(t.jtpt[ijet]) || std::isnan(t.jtphi[ijet]) || std::isnan(t.jty[ijet])) continue;
                if (std::isnan(dt.Dmass[nD]) || std::isnan(dt.Dphi[nD]) || std::isnan(dt.Dy[nD])) continue;

                // Safe to access arrays
                std::cout << "jtpt: " << t.jtpt[ijet] << " Dphi: " << dt.Dphi[nD] << std::endl;

                double dR = std::sqrt(std::pow((t.jty[ijet]-dt.Dy[nD]),2) +
                                    std::pow(acos(cos(t.jtphi[ijet]-dt.Dphi[nD])),2));

                if (dR < 0.3) DmassDistr->Fill(dt.Dmass[nD]);
            }
        }

        // // Loop over jets  ===============================================================================================================
        // for (Int_t ijet = 0; ijet < t.nref; ijet++) {

        //     // if (t.JetPT[ijet]<60||t.JetPT[ijet]>120) continue;
        //     // if (t.IsMuMuTagged[ijet]!=1) continue;
        //     // if (!((t.muCharge1[ijet]==1&&t.muCharge2[ijet]==1)||(t.muCharge1[ijet]==-1&&t.muCharge2[ijet]==-1))) continue;

        //     // if (t.muDiDxy1Err[ijet]<2.78||t.muDiDxy2Err[ijet]<2.78) continue;
        //     // if (t.muPt1[ijet]<3.5||t.muPt2[ijet]<3.5) continue;
        //     // if (t.DRJetmu1[ijet]>0.3||t.DRJetmu2[ijet]>0.3) continue;

        //     // cout << t.svtxpt->size() << "-----------------------"<< endl;
        //     // if (!t.svtxpt) continue;
        //     // if (!t.svtxpt || t.svtxpt->empty()) continue;

        //     // for (size_t i = 0; i < t.svtxpt->size(); i++) {
        //     //     std::cout << "svtxpt[" << i << "] = " << t.svtxpt->at(i) << std::endl;
        //     // }

        //     // const auto& svpt = *t.svtxpt;

        //     // int bestIndex = -1;
        //     // float bestPt = -1.0;

        //     // // Loop through and find highest pt
        //     // for (int i = 0; i < (int)svpt.size(); i++) {
        //     //     float pt = svpt[i];
        //     //     if (!std::isfinite(pt)) continue; // skip NaN or inf

        //     //     if (pt > bestPt) {
        //     //         bestPt = pt;
        //     //         bestIndex = i;
        //     //     }
        //     // }

        //     // // If no valid SV found, skip
        //     // if (bestIndex < 0)
        //     //     continue;

        //     // const auto& svpt = *t.svtxpt;

        //     // int best1 = -1;      // index of highest pt
        //     // int best2 = -1;      // index of second highest pt
        //     // float pt1 = -1.0;    // highest pt
        //     // float pt2 = -1.0;    // second highest pt

        //     // for (int i = 0; i < (int)svpt.size(); i++) {

        //     //     float pt = svpt[i];
        //     //     if (!std::isfinite(pt)) continue;  // skip NaN, inf, corrupted values

        //     //     if (pt > pt1) {
        //     //         // shift the old best to second best
        //     //         pt2 = pt1;
        //     //         best2 = best1;

        //     //         pt1 = pt;
        //     //         best1 = i;
        //     //     }
        //     //     else if (pt > pt2) {
        //     //         pt2 = pt;
        //     //         best2 = i;
        //     //     }
        //     // }

        //     // Must have at least 2 valid values
        //     // if (best1 < 0 || best2 < 0) continue;

        //     // float diff_pt = pt1 - pt2;

        //     // if (t.svtxpt.empty()) continue; // skip invalid/empty events

        //     // cout << t.svtxpt.size() << endl;
        //     // for (auto i : t.svtxpt){
        //     //     cout << i << endl;
        //     // }
        //     // cout << "EEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEe" << endl;

        //     // std::vector<int> indices;
        //     // indices.reserve(t.svtxpt.size());

        //     // for (int i = 0; i < t.svtxpt.size(); ++i) {
        //     //     if (!std::isnan(t.svtxpt[i])) {
        //     //         indices.push_back(i);
        //     //     }
        //     // }

        //     // if (indices.empty()) continue; // no valid entries

        //     // std::sort(indices.begin(), indices.end(),
        //     //         [&](int a, int b) {
        //     //             return t.svtxpt[a] > t.svtxpt[b];
        //     //         });


        //     // if (indices.size()<1) continue; 

        //     // std::vector<Int_t> indexPtRank;
        //     // for (int i=0, i<t.jtNsvtx[ijet], i++){

        //     //     if (indexPtRank.size()==0) indexPtRank.push_back(t.);
        //     //     for (int ptOfRank : indexPtRank) {
                    
        //     //     }
        //     //     if t.jtPt[]
        //     // }
            
        //     // cout << t.muCharge1[ijet] << endl;
        //     // cout << t.muCharge2[ijet] << endl;
        //     // cout << --- << endl;

        //     // if (!((t.muCharge1[ijet]==1&&t.muCharge2[ijet]==1)||(t.muCharge1[ijet]==-1&&t.muCharge2[ijet]==-1))) continue;
        //     // cout << t.IsMuMuTagged[ijet] << endl;

        //     // if (t.jtpt[ijet]<80||t.jtpt[ijet]>120) continue;

        //     // cout << t.PN_bb[ijet] << endl;
        //     // if (t.PN_bb[ijet]<0.1) continue;
        //     // cout << t.JetPT[ijet] << endl;

        //     // cout << t.svtxpt[0] << endl;

        //     if (t.trkPdgId[ijet]==421||t.trkPdgId[ijet]==411){
                
        //     }

        //     if (t.jtNbHad[ijet]==2){
        //         bb_pt->Fill(t.jtpt[ijet]);
        //     }
        //     else if (t.jtNbHad[ijet]==1){
        //         b_pt->Fill(t.jtpt[ijet]);
        //     }
        //     else if (t.jtNcHad[ijet]==2){
        //         cc_pt->Fill(t.jtpt[ijet]);
        //     }
        //     else if (t.jtNcHad[ijet]==1){
        //         c_pt->Fill(t.jtpt[ijet]);
        //     }
        //     else{
        //         inclusive_pt->Fill(t.jtpt[ijet]);
        //     }
            

        //     // grandTotal+=t.weight;
        //     // inclusive->Fill(t.discr_particleNet_b[ijet]);
            
        //     // if (t.jtNbHad[ijet]==2){
        //     //     if(t.discr_particleNet_bb[ijet]>0.90) ConfusionMatrix->Fill(2.5,2.5);
        //     //     else if(t.discr_particleNet_b[ijet]>0.9) ConfusionMatrix->Fill(1.5,2.5);
        //     //     else ConfusionMatrix->Fill(0.5,2.5);
        //     // }
        //     // if (t.jtNbHad[ijet]==1){
        //     //     if(t.discr_particleNet_bb[ijet]>0.9) ConfusionMatrix->Fill(2.5,1.5);
        //     //     else if(t.discr_particleNet_b[ijet]>0.9) ConfusionMatrix->Fill(1.5,1.5);
        //     //     else ConfusionMatrix->Fill(0.5,1.5);
        //     // }
        //     // else{
        //     //     if(t.discr_particleNet_bb[ijet]>0.9) ConfusionMatrix->Fill(2.5,0.5);
        //     //     else if(t.discr_particleNet_b[ijet]>0.9) ConfusionMatrix->Fill(1.5,0.5);
        //     //     else ConfusionMatrix->Fill(0.5,0.5);
        //     // }
        //     // Bjets->Fill(t.discr_particleNet_b[ijet]);
        //     // total+=t.weight;
        //     // if (t.discr_particleNet_b[ijet]<0.9) continue;
        //     // passedBtag+=t.weight;


        //     // //REQUIREMENTS**********************************************************************
        //     // // Pt and eta cuts
        //     // if (std::abs(t.jteta[ijet]) > 2.) continue;
        //     // if ((t.jtpt[ijet]) < 60 || (t.jtpt[ijet]) > 150) continue; 

        //     // //DATA REQS - use triggers 80+100 for high and 40+60 for low
        //     // // if (t.HLT_HIAK4PFJet80_v1==0&&t.HLT_HIAK4PFJet100_v1==0) continue;
        //     // if (t.HLT_HIAK4PFJet40_v1==0&&t.HLT_HIAK4PFJet60_v1==0) continue;
        //     // if (t.HLT_HIAK4PFJet60_v1==1&&(t.HLT_HIAK4PFJet80_v1==1||t.HLT_HIAK4PFJet100_v1==1)) continue;
        //     // if (t.HLT_HIAK4PFJet40_v1==1&&(t.HLT_HIAK4PFJet60_v1==1||t.HLT_HIAK4PFJet80_v1==1||t.HLT_HIAK4PFJet100_v1==1)) continue;

        //     // if (t.HLT_HIAK4PFJet60_v1==1) weight=1;
        //     // if (t.HLT_HIAK4PFJet40_v1==1) weight=33.917210;

        //     // Pass tight b-tag
        //     // if (t.discr_particleNet_BvsAll[ijet]<0.9) continue;
        //     // // Have at least two secondary vertices
        //     // if (std::abs(t.jtNsvtx[ijet]) <2) continue;
        // }

        }
        // cout << "Passing btag of total 2B: " << passedBtag << "/" << total << endl;
        // cout << grandTotal << endl;
        // inclusive->Scale(1.0/inclusive->Integral());
        // Bjets->Scale(1.0/Bjets->Integral());
        // Bjets->SetLineColor(kRed);
        // inclusive->SetName("inclusive");
        // Bjets->SetName("B");
        // inclusive->SetStats(0);
        // inclusive->Draw();
        // Bjets->Draw("Same");
        // c1->BuildLegend();
        // NormalizeRows(ConfusionMatrix);
        // ConfusionMatrix->GetXaxis()->SetTitle("Predicted");
        // ConfusionMatrix->GetYaxis()->SetTitle("Truth");
        // ConfusionMatrix->SetStats(0);
        // ConfusionMatrix->Draw("colz text");

        // double int_bb = b_pt->Integral("width");
        // double int_b  = b_pt->Integral("width");
        // double int_cc = cc_pt->Integral("width");
        // double int_c  = c_pt->Integral("width");
        // double int_uds= inclusive_pt->Integral("width");

        // // Calculate total integral
        // double totalIntegral = int_bb + int_b + int_cc + int_c + int_uds;

        // // Scale each histogram by the total
        // bb_pt->Scale(1.0 / totalIntegral);
        // b_pt->Scale(1.0 / totalIntegral);
        // cc_pt->Scale(1.0 / totalIntegral);
        // c_pt->Scale(1.0 / totalIntegral);
        // inclusive_pt->Scale(1.0 / totalIntegral);

        // double int_bb = bb_pt->Integral("width");
        // if (int_bb > 0) bb_pt->Scale(1.0 / int_bb);
        
        // double int_b = b_pt->Integral("width");
        // if (int_b > 0) b_pt->Scale(1.0 / int_b);

        // double int_cc = cc_pt->Integral("width");
        // if (int_cc > 0) cc_pt->Scale(1.0 / int_cc);
        
        // double int_c = c_pt->Integral("width");
        // if (int_c > 0) c_pt->Scale(1.0 / int_c);
        
        // double int_uds = inclusive_pt->Integral("width");
        // if (int_uds > 0) inclusive_pt->Scale(1.0 / int_uds);

        // plot_stacked_histogram(bb_pt, b_pt, cc_pt, c_pt, inclusive_pt);

        DmassDistr->Draw();

        // bb_pt->SetLineColor(kRed);
        // bb_pt->Draw();
        // b_pt->SetLineColor(kPink);
        // b_pt->Draw("Same");
        // cc_pt->SetLineColor(kMagenta);
        // cc_pt->Draw("Same");
        // c_pt->SetLineColor(kBlue);
        // c_pt->Draw("Same");
        // inclusive_pt->SetLineColor(kGreen);
        // inclusive_pt->Draw("Same");
        
}