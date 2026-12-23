#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * 360度智能行车辅助系统通信协议
 *
 * 说明：
 * 1. 每个数据包都由 MsgHead + 请求体/响应体组成。
 * 2. 客户端请求功能号使用 REQ_xxx。
 * 3. 服务器响应功能号使用 RESP_xxx。
 * 4. 返回码统一使用 errCode，0表示成功，非0表示失败。
 * 5. 心跳包模块只需要客户端发送请求，服务器不返回响应体。
 * 6. 退出功能只需要客户端发送请求，服务器不返回响应体。
 * 7. 字符串字段发送前建议先 memset 清零，再使用 strncpy 拷贝。
 */


/* ============================================================
 * 通用长度宏定义
 * ============================================================ */
#define ACCOUNT_LEN                 12      /* 手机号：11位 + '\0' */
#define USERNAME_LEN                32      /* 用户名/昵称 */
#define MD5_LEN                     33      /* MD5：32位字符串 + '\0' */
#define VERIFY_CODE_LEN             5       /* 验证码：4位 + '\0' */
#define TIME_LEN                    20      /* 时间字符串：yyyy-mm-dd hh:mm:ss + '\0' */
#define VIDEO_NAME_LEN              41     /* 视频名称长度 */
#define PATH_LEN                    17     /* 路径长度 */
#define VIDEO_LIST_MAX              20      /* 每页最多返回20条视频数据 */
#define IMAGE_LIST_MAX              20      /* 每页最多返回20条图片数据 */

#define FILE_NAME_LEN               41     /* 特征图片名称长度 */
#define FILE_CONTENT_LEN            1000    /* 文件二进制内容长度 */
#define FILE_LOSE_NUM               300     /* 丢包数量 */
/* ============================================================
 * 功能号定义
 * ============================================================ */

/* =========================
 * 基础连接模块
 * ========================= */

/* 心跳包：客户端 -> 服务器，无响应体 */
#define REQ_HEARTBEAT               1       /* 心跳包：验证客户端与服务器连接 */

/* =========================
 * 验证码模块
 * ========================= */

/* 获取验证码 */
#define REQ_VERIFY_CODE             500     /* 客户端请求：获取发送验证码 */
#define RESP_VERIFY_CODE            501     /* 服务器响应：获取验证码结果 */


/* =========================
 * 用户模块
 * ========================= */

/* 注册 */
#define REQ_REGISTER                1000    /* 客户端请求：注册 */
#define RESP_REGISTER               1001    /* 服务器响应：注册结果 */

/* 登录 */
#define REQ_LOGIN                   1002    /* 客户端请求：登录 */
#define RESP_LOGIN                  1003    /* 服务器响应：登录结果 */

/* 退出：客户端 -> 服务器，无响应体 */
#define REQ_EXIT                    1004    /* 客户端请求：退出 */
#define RESP_EXIT                   1005    /* 服务器返回：返回退出情况 */

/* =========================
 * 视频模块
 * ========================= */

/* 上传本地视频信息 */
#define REQ_UPLOAD_VIDEO_INFO       2000    /* 客户端请求：上传本地视频信息 */
#define RESP_UPLOAD_VIDEO_INFO      2001    /* 服务器响应：上传本地视频信息结果 */

/* 获取视频数据列表 */
#define REQ_GET_VIDEO_LIST          2002    /* 客户端请求：获取视频数据列表 */
#define RESP_GET_VIDEO_LIST         2003    /* 服务器响应：获取视频数据列表结果 */
#define RESP_GET_VIDEO_LIST_END     20003   /* 服务器响应：当前页视频信息已经发送结束 */
#define REQ_CHECK_VIDEO_INFO        20004   /* 客户端请求：漏掉的条数请求重传 */
#define RESP_RESEND_VIDEO_INFO      20006   /* 服务端响应：补发缺失的视频信息*/

/* 获取视频播放记录 */
#define REQ_GET_PLAY_RECORD         2004    /* 客户端请求：获取视频播放记录 */
#define RESP_GET_PLAY_RECORD        2005    /* 服务器响应：获取视频播放记录结果 */

/* 上传视频播放记录 */
#define REQ_UPLOAD_PLAY_RECORD      2006    /* 客户端请求：上传视频播放记录 */
#define RESP_UPLOAD_PLAY_RECORD     2007    /* 服务器响应：上传视频播放记录结果 */

/*文件传输协议*/
#define REQ_UPLOAD_FILEINFO         2008    /* 客户端请求：上传碎片文件 */
#define RESP_LOSE_FILEINFO          2009    /* 服务器响应：丢包重传 */
#define REQ_FILEINFO_SEND_OVER      2010    /* 客户端请求：上传碎片文件完毕 */
#define RESP_FILEINFO_SUCCESS       2011    /* 服务器响应：拼接成功 */

/* ===============================================
 * 特征图模块
 * ===============================================  */
#define REQ_GET_IMAGE_LIST          3000       /* 客户端请求：获取图片列表 */
#define RESP_GET_IMAGE_LIST         3001       /* 服务器响应：获取图片列表的单条结果 */
#define RESP_GET_IMAGE_LIST_END     30001      /* 服务器响应：列表发送完成 */

#define REQ_CHECK_IMAGE_INFO        3002       /* 客户端请求：服务器补发缺条 */
#define RESP_RESEND_IMAGE_INFO      3003       /* 服务器响应：补发缺条信息 */

/* ============================================================
 * 通用返回码定义
 * ============================================================ */
#define SUCCESS                     0       /* 成功 */
#define EXIST                       1       /* 账号已存在 */
#define CODEWRONG                   2       /* 验证码错误 */

#define ERR_ACCOUNT_NOT_EXIST       3       /* 账号不存在 */
#define ERR_PASSWORD_WRONG          4       /* 密码错误 */
#define ERR_NOT_LOGIN               5       /* 用户未登录 */
#define ERR_PARAM                   6       /* 参数错误 */
#define ERR_DB                      7       /* 数据库操作失败 */
#define ERR_VIDEO_NOT_EXIST         8       /* 视频不存在 */
#define ERR_SERVER                  9       /* 服务器处理失败 */
#define ERR_ALREADY_LOGIN           10      /* 帐号已登录，请勿重复登录 */

/* ============================================================
 * 视频场景类型定义
 * ============================================================ */
#define SCENE_DRIVING               1       /* 行车 */
#define SCENE_REVERSE               2       /* 倒车 */
#define SCENE_BIRDVIEW              3       /* 鸟瞰 */


/* ============================================================
 * 通信结构体定义
 * ============================================================ */
#pragma pack(push, 1)


/* ============================================================
 * 通用消息头
 * ============================================================ */

/*
 * 所有客户端请求和服务器响应都建议使用该消息头。
 * 发送格式：MsgHead + 对应的请求体/响应体。
 * cmd      ：功能号，例如 REQ_LOGIN 或 RESP_LOGIN。
 * body_len ：后续结构体长度，例如 sizeof(LoginReq)。
 */
typedef struct
{
    int cmd;                                /* 功能号 */
    int body_len;                           /* 消息体长度，单位字节 */
    unsigned int crc32;                     /*CRC校验*/
} MsgHead;


/* ============================================================
 * 基础连接模块：心跳包
 * ============================================================ */

/*
 * 客户端请求号：REQ_HEARTBEAT
 * 服务器不返回响应体
 */
typedef struct
{
    char account[ACCOUNT_LEN];          /* 已登录用户手机号 */
} HeartBeatReq;



/* ============================================================
 * 验证码模块：获取发送验证码
 * ============================================================ */

/*
 * 客户端请求号：REQ_VERIFY_CODE
 */
typedef struct
{
    char account[ACCOUNT_LEN];          /* 手机号 */
} VerifyCodeReq;

/*
 * 服务器响应号：RESP_VERIFY_CODE
 */
typedef struct
{
    int errCode;                            /* 0=成功，非0=失败 */
    char verify_code[VERIFY_CODE_LEN];      /* 4位验证码，英文和数字混合 + '\0' */
} VerifyCodeResp;


/* ============================================================
 * 用户模块：注册
 * ============================================================ */

/*
 * 客户端请求号：REQ_REGISTER
 */
typedef struct
{
    char account[ACCOUNT_LEN];              /* 手机号 */
    char username[USERNAME_LEN];            /* 用户名/昵称 */
    char pwd_md5[MD5_LEN];                  /* MD5后的密码，32位字符串 + '\0' */
    char verify_code[VERIFY_CODE_LEN];      /* 验证码 */
} RegisterReq;

/*
 * 服务器响应号：RESP_REGISTER
 */
typedef struct
{
    int errCode;                            /* 0=成功，1=账号已存在，2=验证码错误 */
} RegisterResp;


/* ============================================================
 * 用户模块：登录
 * ============================================================ */

/*
 * 客户端请求号：REQ_LOGIN
 */
typedef struct
{
    char account[ACCOUNT_LEN];              /* 手机号 */
    char pwd_md5[MD5_LEN];                  /* MD5后的密码，32位字符串 + '\0' */
} LoginReq;

/*
 * 服务器响应号：RESP_LOGIN
 */
typedef struct
{
    int errCode;                            /* 0=成功，其他=失败 */
    char username[USERNAME_LEN];            /* 用户名/昵称 */
} LoginResp;


/* ============================================================
 * 用户模块：退出
 * ============================================================ */

/*
 * 客户端请求号：REQ_EXIT
 * 服务器不返回响应体
 */
typedef struct
{
    char account[ACCOUNT_LEN];              /* 手机号 */
} ExitReq;

/*
 * 服务器返回号：RESP_EXIT
 * 返回是否成功退出
 */
 typedef struct
 {
     int errCode;                        /* 0=成功，非0=失败 */
 }ExitResp;

/* ============================================================
 * 视频模块：上传本地视频信息
 * ============================================================ */

/*
 * 客户端请求号：REQ_UPLOAD_VIDEO_INFO
 */
typedef struct
{
    char account[ACCOUNT_LEN];              /* 手机号 */
    char video_name[VIDEO_NAME_LEN];        /* 视频名称 */
    char local_path[PATH_LEN];              /* 客户端本地视频路径 */
    int video_duration;                     /* 视频总时长，单位秒 */
    long long file_size;                      /* 视频文件大小，单位字节 */
    //  int scene_type;                         /* 场景类型：1行车，2倒车，3鸟瞰 */
    char record_time[TIME_LEN];             /* 录制时间 */
} UploadVideoInfoReq;

/*
 * 服务器响应号：RESP_UPLOAD_VIDEO_INFO
 */
typedef struct
{
    int errCode;                            /* 0=成功，非0=失败 */
} UploadVideoInfoResp;


/* ============================================================
 * 视频模块：获取视频数据列表
 * ============================================================ */

/*
 * 客户端请求号：REQ_GET_VIDEO_LIST
 */
typedef struct
{
    char account[ACCOUNT_LEN];              /* 手机号 */
    int page_no;                            /* 当前页码，从1开始 */
    int page_size;                          /* 每页数量 */
} GetVideoListReq;

/*
 * 单条视频信息
 */
typedef struct
{
    char video_name[VIDEO_NAME_LEN];        /* 视频名称 */
    char local_path[PATH_LEN];              /* 客户端本地视频路径 */
    int video_duration;                     /* 视频总时长，单位秒 */
    int last_seek;                          /* 上次播放进度，单位秒 */
} VideoInfo;

/*
 * 服务器响应号：RESP_GET_VIDEO_LIST
 */
typedef struct
{
    int errCode;                        /* 0=成功 7=ERR_DB*/
    int current_count;                  /* 当前页总数量 */
    int current_index;                  /* 当前是第几条 */
    VideoInfo info;                     /* 单条视频信息 */
} VIDEO_INFO_RESP;

/*
 *  服务器响应号：RESP_GET_VIDEO_LIST_END
 */
typedef struct
{
    int errCode;                        /* 0=成功 */
} VIDEO_LIST_END;

/*
 *  客户端请求号：REQ_CHECK_VIDEO_INFO
 * 作用：
 * 客户端发现部分视频信息缺失
 * 请求服务器补发
 *
 * 举例：
 * 当前页共5条
 * 实际收到：
 * 1 2 4 5
 *
 * 缺少：
 * 3
 *
 * 则：
 * count = 1
 * arr[0] = 3
 *
 * 客户端请求号：REQ_CHECK_VIDEO_INFO
 *
*/
typedef struct
{
    char account[ACCOUNT_LEN];          /* 用户手机号 */
    int page_no;                        /* 当前页码，从1开始 */
    int page_size;                      /* 每页数量 */

    int count;                          /* 缺失数量 */
    int arr[VIDEO_LIST_MAX];            /* 缺失序号数组 */
} VIDEO_CHECK_REQ;

/* ============================================================
 * 服务器响应号：RESP_RESEND_VIDEO_INFO
 *
 * 作用：
 * 服务端补发缺失的视频信息
 *
 * 协议结构与 VIDEO_INFO_RESP 相同
 * ============================================================ */
typedef struct
{
    int errCode;                        /* 0=成功 7=ERR_DB*/
    int current_count;                  /* 当前页总数量 */
    int current_index;                  /* 当前是第几条 */
    VideoInfo info;                     /* 单条视频信息 */
} VIDEO_RESEND_RESP;

/* ============================================================
 * 视频模块：获取视频播放记录
 * ============================================================ */

/*
 * 客户端请求号：REQ_GET_PLAY_RECORD
 */
typedef struct
{
    char account[ACCOUNT_LEN];              /* 手机号 */
    char video_name[VIDEO_NAME_LEN];        /* 视频名称 */
} GetPlayRecordReq;

/*
 * 服务器响应号：RESP_GET_PLAY_RECORD
 */
typedef struct
{
    int errCode;                            /* 0=成功，非0=失败 */
    char video_name[VIDEO_NAME_LEN];        /* 视频名称 */
    int video_seek;                         /* 上次播放进度，单位秒 */
} GetPlayRecordResp;


/* ============================================================
 * 视频模块：上传视频播放记录
 * ============================================================ */

/*
 * 客户端请求号：REQ_UPLOAD_PLAY_RECORD
 */
typedef struct
{
    char account[ACCOUNT_LEN];              /* 手机号 */
    char video_name[VIDEO_NAME_LEN];        /* 视频名称 */
    int video_seek;                         /* 当前播放进度，单位秒 */
} UploadPlayRecordReq;

/*
 * 服务器响应号：RESP_UPLOAD_PLAY_RECORD
 */
typedef struct
{
    int errCode;                            /* 0=成功，非0=失败 */
} UploadPlayRecordResp;

/* ============================================================
 * 文件传输模块：文件拆分传输与拼接
 * ============================================================ */

/*
 * 客户端请求号：REQ_UPLOAD_FILEINFO
 */
typedef struct
{
    char account[ACCOUNT_LEN];	//文件属于哪个用户   int userid   	存
    char filename[FILE_NAME_LEN];	//文件名称						存储
    char client_path[PATH_LEN];     //客户端原始图片路径
    int number;			//拆解出文件碎片总个数			存
    int length;			//原文件字节数大小				存

    int fileIndex;			//当前这个碎片的序号				存
    int fileLength;		//当前这个碎片的字节数			取值+=sum
    char content[FILE_CONTENT_LEN];	//文件二进制内容					存
}FILEINFO;

/*
 * 服务器响应号：RESP_LOSE_FILEINFO
 */
typedef struct
{
    char filename[FILE_NAME_LEN];	//图片名称
    int count;                          //缺失分片数量
    int arr [FILE_LOSE_NUM];			//丢的序号
}FILECHECK;

/*
 * 客户端请求号：REQ_FILEINFO_SEND_OVER
 */
typedef struct
{
    char account[ACCOUNT_LEN];          //用户手机号
    char filename[FILE_NAME_LEN];       //图片名称
}FILEEND;

/*
 * 服务器响应号：RESP_FILEINFO_SUCCESS
 */
typedef struct
{
    char filename[FILE_NAME_LEN];	//图片名称
}FILESUCCESS;

/* ============================================================
 * 特征图模块：获取特征图列表
 * ============================================================ */

 /*
  * 客户端请求号：REQ_GET_IMAGE_LIST
  */
typedef struct
{
    char account[ACCOUNT_LEN];          /* 用户手机号 */
    int page_no;                        /* 当前页码 */
    int page_size;                      /* 每页数量 */
} GetImageListReq;

/*
 * 单条图片信息
 */
typedef struct
{
    char image_name[FILE_NAME_LEN];     /* 图片名称 */
    char client_path[PATH_LEN];         /* 客户端图片路径 */
} ImageInfo;

/*
 * 服务器响应号：RESP_GET_IMAGE_LIST
 */
typedef struct
{
    int errCode;                        /* 0=成功 7=ERR_DB*/
    int current_count;                  /* 当前返回数量 */
    int current_index;                  /* 当前是第几条 */
    ImageInfo image_list;               /* 单条图像列表信息 */
} GetImageListResp;

/* ============================================================
 * 服务器响应号：RESP_GET_IMAGE_LIST_END
 * ============================================================ */
typedef struct
{
    int errCode;                        /* 0=成功 */
} IMAGE_LIST_END;

/* ============================================================
 * 客户端请求号：REQ_CHECK_IMAGE_INFO
 * ============================================================ */
typedef struct
{
    char account[ACCOUNT_LEN];          /* 用户手机号 */
    int page_no;                        /* 当前页码 */
    int page_size;                      /* 每页数量 */
    int count;                          /* 缺失数量 */
    int arr[IMAGE_LIST_MAX];            /* 缺失序号数组 */
} IMAGE_CHECK_REQ;

/* ============================================================
 * 服务器响应号：RESP_RESEND_IMAGE_INFO
 * ============================================================ */
typedef struct
{
    int errCode;                        /* 0=成功 7=ERR_DB*/
    int current_count;                  /* 当前页总数量 */
    int current_index;                  /* 当前是第几条 */
    ImageInfo info;                     /* 单条图片信息 */
} IMAGE_RESEND_RESP;

#pragma pack(pop)

#ifdef __cplusplus
}
#endif

#endif /* PROTOCOL_H */
