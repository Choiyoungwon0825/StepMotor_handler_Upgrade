
// StepMotor_handlerDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "StepMotor_handler.h"
#include "StepMotor_handlerDlg.h"
#include "afxdialogex.h"
#include <cstdint>
#include <vector>
#include <iostream>
#include <iomanip>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

HWND hCommWnd;
const CString run_Alarm_text = _T("[Alarm] 작동 중 설정 변경은 정지 후 재동작 시 적용됩니다.\r\n");

#define TIMER_TIME_RUN		1000

// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{

}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CStepMotorhandlerDlg 대화 상자



CStepMotorhandlerDlg::CStepMotorhandlerDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_STEPMOTOR_HANDLER_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_iStopBit = 0;
	m_iSerialPort = 5;
	m_iParity = 0;
	m_iDataBit = 3;
	m_iBaudRate = 1;
}

void CStepMotorhandlerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PortCOMBO, m_PotNum);
	DDX_Control(pDX, IDC_EDIT_LOG, m_edit_log);
	DDX_Control(pDX, IDC_CHECK_CLOCKWISE, m_chk_clockwise);
	DDX_Control(pDX, IDC_SPEED_SLIDER, m_Speed_Slider);
	DDX_Control(pDX, IDC_ACC_DEC_LEVEL_SLIDER, m_Level_Slider);
	DDX_Control(pDX, IDC_CYCLE_WORK_TIME_SLIDER, m_Cycle_time_Slider);
	DDX_Control(pDX, IDC_PROTOCOL_WRITE_LIST, m_Write_List_Ctrl);
}

BEGIN_MESSAGE_MAP(CStepMotorhandlerDlg, CDialogEx)
	ON_MESSAGE(WM_COMM_READ, OnCommunication) //추가
	ON_WM_HSCROLL()
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_OpenBTN, &CStepMotorhandlerDlg::OnBnClickedOpenbtn)
	ON_BN_CLICKED(IDC_CloseBTN, &CStepMotorhandlerDlg::OnBnClickedClosebtn)
	ON_BN_CLICKED(IDC_USE_SERIAL_BTN, &CStepMotorhandlerDlg::OnBnClickedUseSerialBtn)
	ON_BN_CLICKED(IDC_NO_SERIAL_BTN, &CStepMotorhandlerDlg::OnBnClickedNoSerialBtn)
	ON_BN_CLICKED(IDC_CW_BTN, &CStepMotorhandlerDlg::OnBnClickedCwBtn)
	ON_BN_CLICKED(IDC_CCW_BTN, &CStepMotorhandlerDlg::OnBnClickedCcwBtn)
	ON_BN_CLICKED(IDC_STOP_BTN, &CStepMotorhandlerDlg::OnBnClickedStopBtn)
	ON_BN_CLICKED(IDC_SET_LASTING_TURN_BTN, &CStepMotorhandlerDlg::OnBnClickedSetLastingTurnBtn)
	ON_BN_CLICKED(IDC_SET_NORMAL_TURN_BTN, &CStepMotorhandlerDlg::OnBnClickedSetNormalTurnBtn)
	ON_BN_CLICKED(IDC_TEST_BTN, &CStepMotorhandlerDlg::OnBnClickedTestBtn)
	ON_BN_CLICKED(IDC_EMERGENCY_STOP_BTN, &CStepMotorhandlerDlg::OnBnClickedEmergencyStopBtn)
	ON_BN_CLICKED(IDC_ACC_BTN, &CStepMotorhandlerDlg::OnBnClickedAccBtn)
	ON_BN_CLICKED(IDC_DEC_BTN, &CStepMotorhandlerDlg::OnBnClickedDecBtn)
	ON_BN_CLICKED(IDC_TESTER_BTN, &CStepMotorhandlerDlg::OnBnClickedTesterBtn)
	ON_WM_TIMER()
	ON_EN_CHANGE(IDC_EDIT_CYCLE_CNT, &CStepMotorhandlerDlg::OnEnChangeEditCycleCnt)
	ON_EN_CHANGE(IDC_EDIT_ACCEL, &CStepMotorhandlerDlg::OnEnChangeEditAccel)
	ON_EN_CHANGE(IDC_EDIT_RPM, &CStepMotorhandlerDlg::OnEnChangeEditRpm)
	ON_BN_CLICKED(IDC_CHECK_CLOCKWISE, &CStepMotorhandlerDlg::OnBnClickedCheckClockwise)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_REPEAT_SLIDER, &CStepMotorhandlerDlg::OnNMCustomdrawRepeatSlider)
	ON_EN_CHANGE(IDC_EDIT_REPEAT, &CStepMotorhandlerDlg::OnEnChangeEditRepeat)
	ON_BN_CLICKED(IDC_REPEAT_BTN, &CStepMotorhandlerDlg::OnBnClickedRepeatBtn)
END_MESSAGE_MAP()


// CStepMotorhandlerDlg 메시지 처리기

BOOL CStepMotorhandlerDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}
	hCommWnd = m_hWnd;
	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	
	m_PotNum.SetCurSel(3);
	m_Cycle_time_Slider.SetRange(0, 3600);
	m_Level_Slider.SetRange(1, 49);
	m_Speed_Slider.SetRange(100, 2099);

	SetDlgItemText(IDC_EDIT_CYCLE_CNT, _T("0"));
	SetDlgItemText(IDC_EDIT_ACCEL, _T("1"));
	SetDlgItemText(IDC_EDIT_RPM, _T("1000"));

	m_chk_clockwise.SetCheck(TRUE);
	bRunning = FALSE;
	nSet_Runtime = 0;
	str_edit_log = _T("");

	CRect rt;     // 리스트 컨트롤의 크기를 가져올 변수

	m_Write_List_Ctrl.GetWindowRect(&rt);
	m_Write_List_Ctrl.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);   // 리스트 컨트롤에 선표시 및 Item 선택시 한행 전체 선택



	m_Write_List_Ctrl.InsertColumn(0, TEXT("순번"), LVCFMT_LEFT, rt.Width()*0.333);     // 첫번째
	m_Write_List_Ctrl.InsertColumn(1, TEXT("항목"), LVCFMT_CENTER, rt.Width()*0.333);   // 두번째
	m_Write_List_Ctrl.InsertColumn(2, TEXT("값"), LVCFMT_CENTER, rt.Width()*0.333);   // 세번째

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CStepMotorhandlerDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CStepMotorhandlerDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CStepMotorhandlerDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

CString CStepMotorhandlerDlg::byIndexComPort(int xPort)
{
	CString PortName;
	if (xPort < 4)
	{
		PortName.Format(_T("COM%d"), xPort + 1);
	}
	else if (xPort >= 4)
	{
		PortName.Format(_T("\\\\.\\COM%d"), xPort + 1);
	}
	return PortName;
}

DWORD CStepMotorhandlerDlg::byIndexBaud(int xBaud)
{
	DWORD dwBaud;
	switch (xBaud)
	{
	case 0:		dwBaud = CBR_4800;		break;

	case 1:		dwBaud = CBR_9600;		break;

	case 2:		dwBaud = CBR_14400;		break;

	case 3:		dwBaud = CBR_19200;		break;

	case 4:		dwBaud = CBR_38400;		break;

	case 5:		dwBaud = CBR_56000;		break;

	case 6:		dwBaud = CBR_57600;		break;

	case 7:		dwBaud = CBR_115200;	break;
	}

	return dwBaud;
}

BYTE CStepMotorhandlerDlg::byIndexData(int xData)
{
	BYTE byData;
	switch (xData)
	{
	case 0:	byData = 5;			break;

	case 1:	byData = 6;			break;

	case 2:	byData = 7;			break;

	case 3:	byData = 8;			break;
	}
	return byData;
}

BYTE CStepMotorhandlerDlg::byIndexStop(int xStop)
{
	BYTE byStop;
	if (xStop == 0)
	{
		byStop = ONESTOPBIT;
	}
	else
	{
		byStop = TWOSTOPBITS;
	}
	return byStop;
}

BYTE CStepMotorhandlerDlg::byIndexParity(int xParity)
{
	BYTE byParity;
	switch (xParity)
	{
	case 0:	byParity = NOPARITY;	break;

	case 1:	byParity = ODDPARITY;	break;

	case 2:	byParity = EVENPARITY;	break;
	}

	return byParity;
}

void CStepMotorhandlerDlg::OnBnClickedOpenbtn()
{
	if (m_ComuPort.m_bConnected == FALSE)//포트가 닫혀 있을 경우에만 포트를 열기 위해
	{
		m_iSerialPort = ((CComboBox*)GetDlgItem(IDC_PortCOMBO))->GetCurSel();
		if (m_ComuPort.OpenPort(byIndexComPort(m_iSerialPort), byIndexBaud(m_iBaudRate), byIndexData(m_iDataBit), byIndexStop(m_iStopBit), byIndexParity(m_iParity)))
		{
			m_edit_log.ReplaceSel(_T("접속 되었습니다.\r\n"));
			SetDlgItemText(IDC_STATIC_CONNECT, _T("Connected"));
			Sleep(100);
			OnBnClickedUseSerialBtn();
		}
		else
		{
			m_edit_log.ReplaceSel(_T("접속 실패했습니다.\r\n"));
		}
	}
	else
	{
		m_edit_log.ReplaceSel(_T("이미 포트가 사용 중 입니다.\r\n"));
	}
}


void CStepMotorhandlerDlg::OnBnClickedClosebtn()
{
	m_ComuPort.ClosePort();
	m_edit_log.ReplaceSel(_T("접속을 해제했습니다.\r\n"));
	SetDlgItemText(IDC_STATIC_CONNECT, _T("Not Connected"));
	SetDlgItemText(IDC_STATIC_COMM_MODE, _T(""));
}

DWORD CStepMotorhandlerDlg::send_data(unsigned char* data, int size)
{
	return m_ComuPort.WriteComm(data, size);
}

LRESULT CStepMotorhandlerDlg::OnCommunication(WPARAM wParam, LPARAM lParam)
{
	UpdateData(TRUE);//받는 데이터 타입을 알기 위해
	CString str = _T("");
	CString result;

	unsigned char* data = new unsigned char[1024];
	BYTE aByte; //데이터를 저장할 변수 
	int iSize = (m_ComuPort.m_QueueRead).GetSize(); //포트로 들어온 데이터 갯수
												 //SetCommState에 설정된 내용 때문에 거의 8개씩 들어옴
//	if (iSize != 0)//받은 갯수가 0이 아니면 화면에 들어온 갯수를 설정창에  출력
//	{
//		m_EditReceive.SetSel(0, 0);
//		m_EditReceive.ReplaceSel(size);
//	}
	for (int i = 0; i < iSize; i++)//들어온 갯수 만큼 데이터를 읽어 와 화면에 보여줌
	{
		(m_ComuPort.m_QueueRead).GetByte(&aByte);//큐에서 데이터 한개를 읽어옴
		data[i] = aByte;
		str.Format(_T("[%d]: %02X "), i, data[i]);
		OutputDebugString(str);
	}
	OutputDebugString(_T("\r\n"));

	delete[]data;
	return 1;
}

unsigned short CStepMotorhandlerDlg::modbus_crc16(const unsigned char* data, size_t length)
{
	uint16_t crc = 0xFFFF;

	for (size_t pos = 0; pos < length; pos++) {
		crc ^= data[pos];

		for (int i = 0; i < 8; i++) {
			if (crc & 0x0001) {
				crc >>= 1;
				crc ^= 0xA001;
			}
			else {
				crc >>= 1;
			}
		}
	}
	unsigned char recon_CRC[2];
	recon_CRC[0] = crc >> 8;
	recon_CRC[1] = crc;

	crc = recon_CRC[1] << 8;
	crc += recon_CRC[0];
	return crc; // LSB가 먼저 (low byte first)
}



void CStepMotorhandlerDlg::OnBnClickedUseSerialBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x00;
	senddata[3] = 0x0F;
	senddata[4] = 0x00;
	senddata[5] = 0x01;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	delete[]senddata;

	m_edit_log.ReplaceSel(_T("Serial MODE로 설정됐습니다.\r\n"));
	SetDlgItemText(IDC_STATIC_COMM_MODE, _T("Serial MODE"));
}


void CStepMotorhandlerDlg::OnBnClickedNoSerialBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x00;
	senddata[3] = 0x0F;
	senddata[4] = 0x00;
	senddata[5] = 0x00;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	m_edit_log.ReplaceSel(_T("Controller MODE로 설정됐습니다.\r\n"));
	SetDlgItemText(IDC_STATIC_COMM_MODE, _T("Controller MODE"));

	send_data(senddata, 8);
	delete[]senddata;
}


void CStepMotorhandlerDlg::OnBnClickedCwBtn()
{
	/*
	if (bRunning == TRUE)
	{
		AfxMessageBox(_T("현재 작동중 입니다. 정지 후 다시 시도해주세요."));
		return;
	}
	*/

	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x00;
	senddata[4] = 0x00;
	if (m_chk_clockwise.GetCheck() == TRUE)
		senddata[5] = 0x00;
	else
		senddata[5] = 0x01;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	if (m_chk_clockwise.GetCheck() == TRUE)
	{
		m_edit_log.ReplaceSel(_T("모터가 시계방향 작동을 시작합니다.\r\n"));
	}
	else
		m_edit_log.ReplaceSel(_T("모터가 반시계방향 작동을 시작합니다.\r\n"));

	bRunning = TRUE;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	delete[]senddata;

	KillTimer(TIMER_TIME_RUN);

	if (nSet_Runtime > 4)
	{
		SetTimer(TIMER_TIME_RUN, 1000, NULL);
		nTime_cnt = 0;
	}
}


void CStepMotorhandlerDlg::OnBnClickedCcwBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x00;
	senddata[4] = 0x00;
	senddata[5] = 0x01;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	delete[]senddata;
}


void CStepMotorhandlerDlg::OnBnClickedStopBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x00;
	senddata[4] = 0x00;
	senddata[5] = 0x02;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	m_edit_log.ReplaceSel(_T("모터가 정지 되었습니다.\r\n"));
	bRunning = FALSE;
	KillTimer(TIMER_TIME_RUN);

	send_data(senddata, 8);
	delete[]senddata;
}

void CStepMotorhandlerDlg::OnBnClickedSetLastingTurnBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x01;
	senddata[4] = 0x00;
	senddata[5] = 0x01;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	delete[]senddata;
}


void CStepMotorhandlerDlg::OnBnClickedSetNormalTurnBtn()
{
	int nEdit_time = 0;
	nEdit_time = GetDlgItemInt(IDC_EDIT_CYCLE_CNT);
	nSet_Runtime = nEdit_time;

	CString str_Num;

	str_Num.Format(_T("%d"), num);
             // (n, 0 ) 번째 내용


	if (nEdit_time == 0)
	{
		m_edit_log.ReplaceSel(_T("무한 작동모드가 설정되었습니다.\r\n"));
		if (bRunning == TRUE)
		{
			m_edit_log.ReplaceSel(run_Alarm_text);
		}
		//무한 회전
		unsigned char* senddata;
		senddata = new unsigned char[100];

		senddata[0] = 0x01;
		senddata[1] = 0x06;
		senddata[2] = 0x01;
		senddata[3] = 0x01;
		senddata[4] = 0x00;
		senddata[5] = 0x01;

		unsigned short CRC_code = modbus_crc16(senddata, 6);
		senddata[6] = CRC_code >> 8;
		senddata[7] = CRC_code;

		CString str;
		str.Format(_T("%02X\n"), CRC_code);
		OutputDebugString(str);

		send_data(senddata, 8);
		

		CString str_Time;
		str_Time.Format(_T("%d"), nEdit_time);

		m_Write_List_Ctrl.InsertItem(num, str_Num);        
		m_Write_List_Ctrl.SetItem(num, 1, LVIF_TEXT, _T("Running Time"), NULL, NULL, NULL, NULL);  // (n, 1 ) 번째 내용
		m_Write_List_Ctrl.SetItem(num, 2, LVIF_TEXT, str_Time, NULL, NULL, NULL, NULL);     // (n, 2) 번째 내용

		num++;
		delete[]senddata;
		return;
	}
	else if (nEdit_time < 5 || nEdit_time > 3600)
	{
		AfxMessageBox(_T("Turn time error 5 ~ 3600"));
		return;
	}

	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x01;
	senddata[4] = 0x00;
	senddata[5] = 0x00;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	//delete[]senddata;

	//normal turn 설정 후 시간 넣기
	Sleep(100);

	str_edit_log.Format(_T("작동 시간이 %d 초로 설정됐습니다.\r\n"), nEdit_time);
	m_edit_log.ReplaceSel(str_edit_log);
	if (bRunning == TRUE)
	{
		m_edit_log.ReplaceSel(run_Alarm_text);
	}

	//입력값의 두배 시간을 돌기 때문에 절반을 넣는다
	nEdit_time = (int)(nEdit_time / 2);
	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x02;
	senddata[4] = (nEdit_time >> 8) & 0xFF;
	senddata[5] = nEdit_time & 0xFF;
	CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	send_data(senddata, 8);

	//하위 주소는 굳이 안써도 될듯
	/*
	Sleep(100);

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x03;
	senddata[4] = 0x00;
	senddata[5] = 0x00;
	CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	send_data(senddata, 8);
	*/

	delete[]senddata;

}


void CStepMotorhandlerDlg::OnBnClickedTestBtn()
{
	//CString str_debug;
	int nEdit_RPM = 0;
	nEdit_RPM = GetDlgItemInt(IDC_EDIT_RPM);

	if (nEdit_RPM < 100 || nEdit_RPM > 2099)
	{
		AfxMessageBox(_T("RPM ERROR 100 ~ 2099"));
		return;
	}

	str_edit_log.Format(_T("RPM이 %d 로 설정됐습니다.\r\n"), nEdit_RPM);
	m_edit_log.ReplaceSel(str_edit_log);
	if (bRunning == TRUE)
	{
		m_edit_log.ReplaceSel(run_Alarm_text);
	}

	//끝자리는 소수점이 되기 때문에 10배
	nEdit_RPM = nEdit_RPM * 10;
	//스탭 모터 변경값 2.1 보정 => 실제 RPM 보고 맞춰봐야 함
	nEdit_RPM = (int)(nEdit_RPM / 2.1);

	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x05;
	senddata[4] = (nEdit_RPM >> 8) & 0xFF;  //0x27;
	senddata[5] = nEdit_RPM & 0xFF;			//0x0F;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	delete[]senddata;
}


void CStepMotorhandlerDlg::OnBnClickedEmergencyStopBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x00;
	senddata[3] = 0x0C;
	senddata[4] = 0x00;
	senddata[5] = 0x00;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	bRunning = FALSE;
	KillTimer(TIMER_TIME_RUN);
	m_edit_log.ReplaceSel(_T("모터가 긴급 정지 되었습니다.\r\n"));

	send_data(senddata, 8);
	delete[]senddata;
}


void CStepMotorhandlerDlg::OnBnClickedAccBtn()
{
	int nEdit_Acc = 0;
	nEdit_Acc = GetDlgItemInt(IDC_EDIT_ACCEL);

	if (nEdit_Acc < 1 || nEdit_Acc > 49)
	{
		AfxMessageBox(_T("level ERROR 1 ~ 49"));
		return;
	}

	str_edit_log.Format(_T("가속, 감속이 %d 단계로 설정됐습니다.\r\n"), nEdit_Acc);
	m_edit_log.ReplaceSel(str_edit_log);
	if (bRunning == TRUE)
	{
		m_edit_log.ReplaceSel(run_Alarm_text);
	}

	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x04;
	senddata[4] = 0x00;//(nEdit_Acc >> 8) & 0xFF;
	senddata[5] = nEdit_Acc & 0xFF;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	delete[]senddata;
}


void CStepMotorhandlerDlg::OnBnClickedDecBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x04;
	senddata[4] = 0x00;
	senddata[5] = 0x00;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	delete[]senddata;
}


void CStepMotorhandlerDlg::OnBnClickedTesterBtn()
{
#if 0
	unsigned char* senddata;
	senddata = new unsigned char[8];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x04;
	senddata[4] = 0x00;
	senddata[5] = 0x00;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	delete[]senddata;
#endif
}


void CStepMotorhandlerDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CDialogEx::OnTimer(nIDEvent);

	if (nIDEvent == TIMER_TIME_RUN)
	{
		if (nTime_cnt <= nSet_Runtime)
		{
			CString str_Time;
			str_Time.Format(_T("현재 %d초 경과.\r\n"), nTime_cnt);

			m_edit_log.ReplaceSel(str_Time);

		}
		else
		{
			bRunning = FALSE;
			m_edit_log.ReplaceSel(_T("모터 작동 시간이 끝났습니다.\r\n"));
			KillTimer(TIMER_TIME_RUN);
			nTime_cnt = 0;
		}
		nTime_cnt++;
	}
}

void CStepMotorhandlerDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	if (pScrollBar->GetSafeHwnd() == m_Cycle_time_Slider.GetSafeHwnd())
	{
		int nNewPos = m_Cycle_time_Slider.GetPos();
		n_Cycle_time_Slider_Value = nNewPos;
		UpdateData(TRUE);
		SetDlgItemInt(IDC_EDIT_CYCLE_CNT, n_Cycle_time_Slider_Value);
	}
	if (pScrollBar->GetSafeHwnd() == m_Speed_Slider.GetSafeHwnd())
	{
		int nNewPos = m_Speed_Slider.GetPos();
		n_Speed_Slider_Value = nNewPos;
		UpdateData(TRUE);
		SetDlgItemInt(IDC_EDIT_RPM, n_Speed_Slider_Value);
	}
	if (pScrollBar->GetSafeHwnd() == m_Level_Slider.GetSafeHwnd())
	{
		int nNewPos = m_Level_Slider.GetPos();
		n_Level_Slider_Value = nNewPos;
		UpdateData(TRUE);
		SetDlgItemInt(IDC_EDIT_ACCEL, n_Level_Slider_Value);
	}


	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CStepMotorhandlerDlg::OnEnChangeEditCycleCnt()
{
	CString str_Level;
	int n_Time = 0;

	GetDlgItemText(IDC_EDIT_CYCLE_CNT, str_Level);

	n_Time = _ttoi(str_Level);

	m_Cycle_time_Slider.SetPos(n_Time);

	if (n_Time < 0) {
		AfxMessageBox(_T("0 보다 작을 수 없습니다."));

		SetDlgItemText(IDC_EDIT_CYCLE_CNT, _T("0"));

	}
	else if (n_Time > 3600) {
		AfxMessageBox(_T("3600 보다 클 수 없습니다."));

		SetDlgItemText(IDC_EDIT_CYCLE_CNT, _T("3600"));
	}
}


void CStepMotorhandlerDlg::OnEnChangeEditAccel()
{
	CString str_Level;
	int n_Level = 0;

	GetDlgItemText(IDC_EDIT_ACCEL, str_Level);

	n_Level = _ttoi(str_Level);

	m_Level_Slider.SetPos(n_Level);

	if (n_Level < 1) {
		AfxMessageBox(_T("1 보다 작을 수 없습니다."));

		SetDlgItemText(IDC_EDIT_ACCEL, _T("1"));

	}
	else if (n_Level > 49) {
		AfxMessageBox(_T("49보다 클 수 없습니다."));

		SetDlgItemText(IDC_EDIT_ACCEL, _T("49"));
	}
}


void CStepMotorhandlerDlg::OnEnChangeEditRpm()
{
	CString str_Cycle_Time;
	int n_RPM = 0;

	GetDlgItemText(IDC_EDIT_RPM, str_Cycle_Time);

	n_RPM = _ttoi(str_Cycle_Time);

	m_Speed_Slider.SetPos(n_RPM);

	if (n_RPM <= 0) {

		//SetDlgItemText(IDC_EDIT_RPM, _T("100"));

	}
	else if (n_RPM > 2099) {
		AfxMessageBox(_T("2099보다 클 수 없습니다."));

		SetDlgItemText(IDC_EDIT_RPM, _T("2099"));
	}
}


void CStepMotorhandlerDlg::OnBnClickedCheckClockwise()
{
	if (m_chk_clockwise.GetCheck() == TRUE)
	{
		SetDlgItemText(IDC_CHECK_CLOCKWISE, _T("Clockwise"));
		m_edit_log.ReplaceSel(_T("모터 진행방향이 시계방향으로 설정됐습니다.\r\n"));
	}
	else {

		SetDlgItemText(IDC_CHECK_CLOCKWISE, _T("CounterClockwise"));
		m_edit_log.ReplaceSel(_T("모터 진행방향이 반시계방향으로 설정됐습니다.\r\n"));
	}
}


void CStepMotorhandlerDlg::OnNMCustomdrawRepeatSlider(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;
}


void CStepMotorhandlerDlg::OnEnChangeEditRepeat()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}


void CStepMotorhandlerDlg::OnBnClickedRepeatBtn()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
