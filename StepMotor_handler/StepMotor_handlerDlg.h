
#include "CommThread.h"

// StepMotor_handlerDlg.h: 헤더 파일
//

#pragma once


// CStepMotorhandlerDlg 대화 상자
class CStepMotorhandlerDlg : public CDialogEx
{
// 생성입니다.
public:
	CStepMotorhandlerDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_STEPMOTOR_HANDLER_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()

public :
	CCommThread m_ComuPort;
	int		m_iStopBit;
	int		m_iSerialPort;
	int		m_iParity;
	int		m_iDataBit;
	int		m_iBaudRate;

	CString byIndexComPort(int xPort);// 포트이름 받기 
	DWORD byIndexBaud(int xBaud);// 전송률 받기
	BYTE byIndexData(int xData);//데이터 비트 받기
	BYTE byIndexStop(int xStop);// 스톱비트 받기 
	BYTE byIndexParity(int xParity);// 펠리티 받기	
	DWORD send_data(unsigned char* data, int size);
	CComboBox m_PotNum;
	unsigned short modbus_crc16(const unsigned char* data, size_t length);

	afx_msg LRESULT OnCommunication(WPARAM wParam, LPARAM lParam);// 추가 시킨 내용
	afx_msg void OnBnClickedOpenbtn();
	afx_msg void OnBnClickedClosebtn();
	afx_msg void OnBnClickedUseSerialBtn();
	afx_msg void OnBnClickedNoSerialBtn();
	afx_msg void OnBnClickedCwBtn();
	afx_msg void OnBnClickedCcwBtn();
	afx_msg void OnBnClickedStopBtn();
	afx_msg void OnBnClickedSetLastingTurnBtn();
	afx_msg void OnBnClickedSetNormalTurnBtn();
	afx_msg void OnBnClickedTestBtn();
	afx_msg void OnBnClickedEmergencyStopBtn();
	afx_msg void OnBnClickedAccBtn();
	afx_msg void OnBnClickedDecBtn();
	
	CEdit m_edit_log;
	CButton m_chk_clockwise;
	CSliderCtrl m_Speed_Slider, m_Level_Slider, m_Cycle_time_Slider;
	CListCtrl m_Write_List_Ctrl;

	int num = m_Write_List_Ctrl.GetItemCount();

	int n_Speed_Slider_Value, n_Level_Slider_Value, n_Cycle_time_Slider_Value;

	afx_msg void OnBnClickedTesterBtn();
	afx_msg void OnTimer(UINT_PTR nIDEvent);

	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

private :
	BOOL bRunning;
	int nSet_Runtime;
	int nTime_cnt;
	CString str_edit_log;
	
public:
	afx_msg void OnEnChangeEditCycleCnt();
	afx_msg void OnEnChangeEditAccel();
	afx_msg void OnEnChangeEditRpm();
	afx_msg void OnBnClickedCheckClockwise();
	afx_msg void OnNMCustomdrawRepeatSlider(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEnChangeEditRepeat();
	afx_msg void OnBnClickedRepeatBtn();
};
