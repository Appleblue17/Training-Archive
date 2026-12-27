"use client";
import { Check, ChevronRight, Code, FileText, Layers, Lock, X } from "lucide-react";
import React, { useEffect, useState } from "react";
import Link from "next/link";
import clsx from "clsx";
import { ProblemInfoType, ContestInfoType, FileMetadataType, CodeFileType } from "@/lib/types";
import MetaDataDisplay from "@/components/metadata-display";
import { formatDate } from "@/utils/format";
import { joinUrl } from "@/utils/url";
import { downloadOnlyExtensions, PREFIX_URL } from "@/lib/global";
import PlatformBadge from "@/components/platform-badge";
import {
  CONTEST_METADATA_BANNER,
  FILE_METADATA_BANNER,
  PROBLEM_METADATA_BANNER,
} from "@/lib/metadata-fields";

// Helper: Parse time string to Date object in Beijing time
function parseToBeijingTime(timeStr: string | Date): Date {
  if (timeStr instanceof Date) return timeStr;
  // If the string already has a timezone suffix, parse directly
  if (timeStr.match(/([Zz]|[+-]\d{2}:?\d{2})$/)) {
    return new Date(timeStr);
  }
  // If no timezone info, assume it's in Beijing time (UTC+8)
  return new Date(timeStr + "+08:00");
}

// Helper: Convert seconds to HH:MM:SS
function convertDurationToHHMMSS(duration: number): string {
  const hours = Math.floor(duration / 3600);
  const minutes = Math.floor((duration % 3600) / 60);
  const seconds = duration % 60;
  return `${hours.toString().padStart(2, "0")}:${minutes
    .toString()
    .padStart(2, "0")}:${seconds.toString().padStart(2, "0")}`;
}

// Helper: Check if solved in contest
function isSolvedInContest(
  submitTime: string | Date | null,
  contestEndTime: string | Date | null,
): boolean {
  if (!submitTime || !contestEndTime) return false;
  const submitDate = parseToBeijingTime(submitTime);
  const endDate = parseToBeijingTime(contestEndTime);
  return submitDate <= endDate;
}

// Helper: Get display time for submissions
function getInContestTime(
  submitTime: string | Date | null,
  contestStartTime: string | Date | null,
  contestEndTime: string | Date | null,
): string {
  if (submitTime && contestStartTime && contestEndTime) {
    const submitDate = parseToBeijingTime(submitTime);
    const startDate = parseToBeijingTime(contestStartTime);
    const endDate = parseToBeijingTime(contestEndTime);
    // 仅当提交时间落在比赛窗口内才计算赛内耗时；
    // 早于开始时间的数据（如跨赛季复用题目的历史提交）fallback 显示日期
    if (submitDate && startDate && endDate && submitDate >= startDate && submitDate <= endDate) {
      const timeDiff = submitDate.getTime() - startDate.getTime();
      return convertDurationToHHMMSS(timeDiff / 1000);
    }
  }
  return formatDate(submitTime);
}

// File list component
function ContestFileList({ files, relPath }: { files: FileMetadataType[]; relPath: string }) {
  return (
    <div className="ml-4 mr-2 flex items-center justify-center gap-1">
      <div className="flex items-center rounded-lg border border-gray-600 bg-zinc-800 p-2 text-gray-200">
        <Layers className="size-5" />
      </div>
      <div className="flex flex-1 items-center justify-start gap-6 rounded-lg border border-gray-500 bg-gray-800 px-4 py-2">
        {files.map((file, idx) => {
          const fileName = file.name ?? "";
          const dot = fileName.lastIndexOf(".");
          const ext = dot >= 0 ? fileName.slice(dot).toLowerCase() : "";
          const isDownloadOnly = downloadOnlyExtensions.includes(ext);
          const linkClass = "text-gray-100 transition-colors hover:text-blue-300";
          return (
            <div key={idx} className="flex items-center justify-between">
              {isDownloadOnly ? (
                <a
                  href={joinUrl(PREFIX_URL, relPath, fileName)}
                  download={fileName}
                  className={linkClass}
                >
                  <FileText className="inline-block size-4" />
                  <span className="ml-1">{fileName}</span>
                </a>
              ) : (
                <Link
                  href={joinUrl("/", "view", relPath, fileName)}
                  target="_blank"
                  rel="noopener noreferrer"
                  className={linkClass}
                >
                  <FileText className="inline-block size-4" />
                  <span className="ml-1">{fileName}</span>
                </Link>
              )}
            </div>
          );
        })}
        {files.length === 0 && (
          <div className="text-gray-400">
            No contest files available... Add any statement or solution files to the contest folder?
          </div>
        )}
      </div>
    </div>
  );
}

// Problem row component
function ProblemRow({
  problem,
  idx,
  contestStartTime,
  contestEndTime,
  problemLetter,
  setSelectedProblemIdx,
  setSelectedFileIdx,
}: {
  problem: ProblemInfoType;
  idx: number;
  contestStartTime: string | Date | null;
  contestEndTime: string | Date | null;
  problemLetter: string;
  setSelectedProblemIdx: (idx: number | null) => void;
  setSelectedFileIdx: (idx: number | null) => void;
}) {
  // Find code file for status display
  const codeFileIdx = problem.files.findIndex((f) => f.name!.startsWith("code"));
  const codeFile: CodeFileType | undefined =
    codeFileIdx !== -1 ? (problem.files[codeFileIdx] as CodeFileType) : undefined;

  // Status/time display
  let statusBlock = null;
  if (codeFile) {
    const isInContest = isSolvedInContest(
      codeFile.solve_time || codeFile.submit_time || null,
      contestEndTime || null,
    );
    const displayTime = getInContestTime(
      codeFile.solve_time || codeFile.submit_time || null,
      contestStartTime || null,
      contestEndTime || null,
    );
    const submitStatus: string = codeFile.status || "UKN";

    statusBlock = (
      <div className="flex items-center justify-start gap-4 font-mono text-base">
        <span
          className={clsx({
            "text-gray-300": !isInContest,
            "text-yellow-100/80": isInContest,
          })}
        >
          {displayTime}
        </span>
        <span>
          <span className="inline-block min-w-10 text-right align-middle">{codeFile.size}</span>
          <span className="ml-1 text-gray-400">B</span>
        </span>
        <Link
          href={joinUrl("/", "view", problem.rel_path, codeFile.name!)}
          target="_blank"
          rel="noopener noreferrer"
          className="ml-2 text-gray-100 transition-colors hover:text-blue-300"
          onMouseEnter={() => setSelectedFileIdx(codeFileIdx)}
          onMouseLeave={() => setSelectedFileIdx(null)}
        >
          <Code className="inline-block size-5" />
        </Link>
        <div className="flex justify-end">
          {submitStatus === "AC" ? (
            <Check className="inline-block size-5 text-green-400" />
          ) : (
            <X
              className={clsx("inline-block size-5 text-gray-400/80", {
                "text-red-400/80": submitStatus === "WA",
                "text-purple-400/80": submitStatus === "RE",
                "text-yellow-400/80": submitStatus === "TLE" || submitStatus === "TL",
              })}
            />
          )}
          <span className="ml-1 inline-block min-w-8 text-gray-400">{submitStatus}</span>
        </div>
      </div>
    );
  }

  return (
    <div
      key={idx}
      onMouseEnter={() => setSelectedProblemIdx(idx)}
      onMouseLeave={() => setSelectedProblemIdx(null)}
      className="flex h-9 items-center justify-between pl-6 hover:bg-gray-700/40"
    >
      {/* Problem name and files */}
      <div className="flex items-center justify-start">
        {problem.solved ? (
          <Check className="inline-block size-4 text-green-400" />
        ) : (
          <ChevronRight className="inline-block size-4 text-gray-200" />
        )}

        <a
          href={problem.link || ""}
          target="_blank"
          rel="noopener noreferrer"
          onClick={(e) => e.stopPropagation()}
          className="ml-3 mr-8 text-base text-gray-100 transition-colors hover:text-blue-300"
        >
          {problemLetter}. {problem.name || `Problem ${idx + 1}`}
        </a>

        {/* Problem files */}
        {problem.files
          .filter((file) => file.name && !file.name.startsWith("code"))
          .map((file, fileIdx) => (
            <div
              key={fileIdx}
              onMouseEnter={() => setSelectedFileIdx(fileIdx)}
              onMouseLeave={() => setSelectedFileIdx(null)}
              className="flex items-center justify-between"
            >
              <Link
                href={joinUrl("/", "view", problem.rel_path, file.name!)}
                target="_blank"
                rel="noopener noreferrer"
                className="p-2 text-gray-100 transition-colors hover:text-blue-300"
              >
                {file.name?.includes("code") ? (
                  <Code className="inline-block size-5" />
                ) : (
                  <FileText className="inline-block size-4" />
                )}
                <span className="ml-1">{file.name}</span>
              </Link>
            </div>
          ))}
      </div>
      {/* Submitted file status */}
      {statusBlock}
    </div>
  );
}

// Expand block for contest details
function ContestExpandBlock({
  contest,
  showExpandedContent,
  problemLetters,
  setSelectedProblemIdx,
  setSelectedFileIdx,
  displayMetadataName,
  displayMetadata,
  displayMetadataBanner,
  colSpan,
}: {
  contest: ContestInfoType;
  showExpandedContent: boolean;
  problemLetters: string[];
  setSelectedProblemIdx: (idx: number | null) => void;
  setSelectedFileIdx: (idx: number | null) => void;
  displayMetadataName: string | null;
  displayMetadata: FileMetadataType | ProblemInfoType | ContestInfoType | null;
  displayMetadataBanner: string[];
  colSpan: number;
}) {
  return (
    <tr>
      <td colSpan={colSpan} className={"border-b border-gray-700 p-0"}>
        <div
          className="relative overflow-hidden bg-neutral-900 transition-all duration-500 ease-out"
          style={{
            height: showExpandedContent ? "540px" : "0px",
            opacity: showExpandedContent ? 1 : 0,
          }}
        >
          <div className="my-2 h-[530px] overflow-auto">
            <div className="mt-1 flex w-3/4 flex-grow flex-col gap-2">
              {/* Contest files */}
              <ContestFileList files={contest.files} relPath={contest.rel_path} />
              {/* Problems list */}
              <div className="flex flex-col">
                {contest.problems.map((problem, pIdx) => (
                  <ProblemRow
                    key={pIdx}
                    problem={problem}
                    idx={pIdx}
                    contestStartTime={contest.start_time || null}
                    contestEndTime={contest.end_time || null}
                    problemLetter={problemLetters[pIdx]}
                    setSelectedProblemIdx={setSelectedProblemIdx}
                    setSelectedFileIdx={setSelectedFileIdx}
                  />
                ))}
                {contest.problems.length === 0 && (
                  <div className="text-center text-base text-gray-300">No problems available</div>
                )}
              </div>
            </div>
          </div>
          <div className="absolute right-0 top-2 w-1/4 px-4">
            <MetaDataDisplay
              name={displayMetadataName || undefined}
              metadata={displayMetadata as FileMetadataType}
              metadataBanner={displayMetadataBanner}
            />
          </div>
        </div>
      </td>
    </tr>
  );
}

// Contest row component
function ContestRow({
  contest,
  idx,
  expandedRow,
  setExpandedRow,
  showExpandedContent,
  setShowExpandedContent,
  problemLetters,
  setSelectedProblemIdx,
  setSelectedFileIdx,
  displayMetadataName,
  displayMetadata,
  displayMetadataBanner,
  colSpan,
}: {
  contest: ContestInfoType;
  idx: number;
  expandedRow: number | null;
  setExpandedRow: (idx: number | null) => void;
  showExpandedContent: boolean;
  setShowExpandedContent: (show: boolean) => void;
  problemLetters: string[];
  setSelectedProblemIdx: (idx: number | null) => void;
  setSelectedFileIdx: (idx: number | null) => void;
  displayMetadataName: string | null;
  displayMetadata: FileMetadataType | ProblemInfoType | ContestInfoType | null;
  displayMetadataBanner: string[];
  colSpan: number;
}) {
  if (contest.hidden) {
    return null; // Skip rendering if contest is hidden
  }

  const isProtected = !!contest.protected;

  const handleRowClick = () => {
    if (expandedRow === idx) {
      setShowExpandedContent(false);
      // Wait for 500ms before collapsing
      setTimeout(() => {
        setExpandedRow(null);
      }, 500);
    } else if (expandedRow === null) {
      setExpandedRow(idx);
      setTimeout(() => {
        setShowExpandedContent(true);
      }, 10);
    } else {
      // no animation
      setExpandedRow(idx);
    }
  };

  const totalProblems = contest.problems.length;
  const solvedProblems = contest.problems.filter((p) => p.solved).length;

  return (
    <React.Fragment>
      <tr
        role="button"
        tabIndex={0}
        aria-expanded={expandedRow === idx}
        aria-label={isProtected ? `${contest.name} (受保护)` : contest.name}
        className="cursor-pointer border-b border-gray-700 bg-zinc-800/80 hover:bg-gray-700/40"
        onClick={handleRowClick}
        onKeyDown={(e) => {
          if (e.key === "Enter" || e.key === " ") {
            e.preventDefault();
            handleRowClick();
          }
        }}
      >
        <td className="border-r border-gray-600 px-2 py-2 text-center text-gray-100">
          {contest.date}
        </td>
        <td className="relative border-r border-gray-600 px-2 py-2 text-center">
          {/* Background fill layer */}
          {totalProblems > 0 && (
            <div
              className={clsx("absolute left-0 top-0 z-0 h-full border-r border-gray-700/60", {
                "bg-emerald-900/20": solvedProblems < totalProblems,
                "bg-cyan-800/30": solvedProblems === totalProblems,
              })}
              style={{
                width: `${(solvedProblems / totalProblems) * 100}%`,
                pointerEvents: "none",
              }}
            />
          )}
          {/* Platform badge */}
          <PlatformBadge platform={contest.platform} />
          {/* Contest name with link */}
          <a
            href={contest.link || ""}
            target="_blank"
            rel="noopener noreferrer"
            title={contest.name}
            onClick={(e) => e.stopPropagation()}
            className="relative z-10 break-keep text-gray-100 transition-colors hover:text-blue-300"
          >
            {contest.name}
          </a>
          {isProtected && (
            <span
              className="relative z-10 ml-2 inline-flex items-center gap-1 text-xs text-amber-300"
              title="该比赛资源需要密码才能查看"
            >
              <Lock className="size-3.5" />
              Protected
            </span>
          )}
        </td>
        {problemLetters.map((letter: string, pIdx: number) => {
          if (pIdx < contest.problems.length) {
            const problem = contest.problems[pIdx];
            const solvedInContest = isSolvedInContest(
              problem.solve_time || problem.submit_time || null,
              contest.end_time || null,
            );
            const attempted = !!(problem.solve_time || problem.submit_time);
            const statusTitle = problem.solved
              ? solvedInContest
                ? "Solved in contest"
                : "Solved after contest"
              : attempted
                ? "Attempted but not solved"
                : "Not attempted";
            return (
              <td
                key={letter}
                title={statusTitle}
                aria-label={`Problem ${letter}: ${statusTitle}`}
                className={clsx("relative border-r border-gray-700 text-center text-base", {
                  "bg-green-400/40": problem.solved && solvedInContest,
                  "bg-emerald-400/30": problem.solved && !solvedInContest,
                  "bg-amber-400/40": !problem.solved && attempted,
                })}
              >
                <a
                  href={problem.link || ""}
                  target="_blank"
                  rel="noopener noreferrer"
                  onClick={(e) => e.stopPropagation()}
                  className={clsx("text-gray-100 transition-colors hover:text-blue-300", {
                    "text-white": problem.solved,
                  })}
                >
                  {letter}
                </a>
                {problem.solved && (
                  <Check className="absolute bottom-0 right-0 size-4" />
                )}
              </td>
            );
          } else {
            return (
              <td
                key={letter}
                className={clsx("border-r border-gray-700 text-center text-base", {
                  "border-dashed bg-slate-800/30": pIdx > 13,
                })}
              />
            );
          }
        })}
      </tr>
      {/* Expanded block for contest details */}
      {expandedRow === idx && (
        <ContestExpandBlock
          contest={contest}
          showExpandedContent={showExpandedContent}
          problemLetters={problemLetters}
          setSelectedProblemIdx={setSelectedProblemIdx}
          setSelectedFileIdx={setSelectedFileIdx}
          displayMetadataName={displayMetadataName}
          displayMetadata={displayMetadata}
          displayMetadataBanner={displayMetadataBanner}
          colSpan={colSpan}
        />
      )}
    </React.Fragment>
  );
}

// Main contest table component
export default function ContestTable({ contests }: { contests: ContestInfoType[] }) {
  const [expandedRow, setExpandedRow] = useState<number | null>(null);
  const [showExpandedContent, setShowExpandedContent] = useState<boolean>(false);

  const [selectedProblemIdx, setSelectedProblemIdx] = useState<number | null>(null);
  const [selectedFileIdx, setSelectedFileIdx] = useState<number | null>(null);

  const [displayMetadataName, setDisplayMetadataName] = useState<string | null>(null);
  const [displayMetadata, setDisplayMetadata] = useState<
    FileMetadataType | ProblemInfoType | ContestInfoType | null
  >(null);
  const [displayMetadataBanner, setDisplayMetadataBanner] = useState<string[]>([]);

  useEffect(() => {
    if (selectedFileIdx !== null && expandedRow !== null && selectedProblemIdx !== null) {
      // Show file metadata
      const contest = contests[expandedRow];
      const problem = contest.problems[selectedProblemIdx];
      if (!problem) return; // 受保护比赛详情在 ResourceGate 内自行处理
      const file = problem.files[selectedFileIdx];
      setDisplayMetadataName("File");
      setDisplayMetadata(file);
      setDisplayMetadataBanner(FILE_METADATA_BANNER);
    } else if (selectedProblemIdx !== null && expandedRow !== null) {
      // Show problem metadata
      const contest = contests[expandedRow];
      const problemInfo = contest.problems[selectedProblemIdx];
      if (!problemInfo) return; // 受保护比赛详情在 ResourceGate 内自行处理
      setDisplayMetadataName("Problem");
      setDisplayMetadata(problemInfo);
      setDisplayMetadataBanner(PROBLEM_METADATA_BANNER);
    } else if (expandedRow !== null) {
      // Show contest metadata
      const contestInfo = contests[expandedRow];
      setDisplayMetadataName("Contest");
      setDisplayMetadata(contestInfo);
      setDisplayMetadataBanner(CONTEST_METADATA_BANNER);
    }
  }, [expandedRow, selectedProblemIdx, selectedFileIdx, contests]);

  // 题号列数：至少 17 列（v0.1.0 行为，保证表格结构稳定），超出 17 题的比赛动态扩展
  const maxProblems = Math.max(17, ...contests.map((c) => c.problems.length));
  const problemLetters = Array.from({ length: maxProblems }, (_, i) =>
    String.fromCharCode(65 + i),
  );
  const colSpan = maxProblems + 2;

  return (
    <table
      aria-label="Contests"
      className="w-[calc(100%+144px)] table-fixed border-2 border-gray-600 text-sm"
    >
      <thead>
        <tr className="border-b-2 border-gray-500">
          <th className="w-32 whitespace-nowrap border-r border-gray-600 bg-gray-800 px-2 py-2 text-center text-gray-200">
            Date
          </th>
          <th className="w-auto border-r border-gray-600 bg-gray-800 px-2 py-2 text-center text-gray-200">
            Title
          </th>
          {problemLetters.map((letter) => (
            <th
              key={letter}
              className="w-12 border-r border-gray-700 bg-gray-800 text-center text-base text-gray-200"
            >
              {letter}
            </th>
          ))}
        </tr>
      </thead>
      <tbody>
        {contests.map((contest, idx) => (
          <ContestRow
            key={idx}
            contest={contest}
            idx={idx}
            expandedRow={expandedRow}
            setExpandedRow={setExpandedRow}
            showExpandedContent={showExpandedContent}
            setShowExpandedContent={setShowExpandedContent}
            problemLetters={problemLetters}
            setSelectedProblemIdx={setSelectedProblemIdx}
            setSelectedFileIdx={setSelectedFileIdx}
            displayMetadataName={displayMetadataName}
            displayMetadata={displayMetadata}
            displayMetadataBanner={displayMetadataBanner}
            colSpan={colSpan}
          />
        ))}
      </tbody>
    </table>
  );
}
